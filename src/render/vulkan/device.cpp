#include "device.hpp"
#include <sstream>
#include <set>
#include <vulkan/vulkan.h>
#include <render/vulkan/util.hpp>
#include <util/logger.hpp>
#include <vector>
#include <cstring>

namespace singularity {

Device::Device() {}
Device::~Device() {}

bool Device::init(VkInstance instance, VkSurfaceKHR surface, const std::vector<const char*>& extensions) {
    this->instance = instance;
    this->surface = surface;
    this->extensions = extensions;

    if (!get_physical()) {
        Log::error() << "Failed to find physical device";
        return false;
    }
    
    if (!create_logical()) {
        Log::error() << "Failed to create Vulkan device";
        return false;
    }

    get_queues();

    Log::info() << "Vulkan device is created";
    
    return true;    
}

void Device::destroy() {
    if (device != VK_NULL_HANDLE) {
        vkDestroyDevice(device, nullptr);
        device = VK_NULL_HANDLE;
    } else {
        Log::error() << "Vulkan device is null";
    }
}

QueueFamilyIndices Device::get_device_queues(VkPhysicalDevice device) {
    QueueFamilyIndices indices;

    uint32_t count = 0;

    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &count,
        nullptr
    );

    std::vector<VkQueueFamilyProperties> families(count);

    vkGetPhysicalDeviceQueueFamilyProperties(
        device,
        &count,
        families.data()
    );

    for (uint32_t i = 0; i < count; ++i) {
        const auto& family = families[i];

        // Графическая очередь
        if (family.queueCount > 0 &&
            (family.queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
            indices.graphics = i;
        }

        // Очередь презентации
        VkBool32 presentSupported = VK_FALSE;

        VkResult result = vkGetPhysicalDeviceSurfaceSupportKHR(
            device,
            i,
            surface,
            &presentSupported
        );

        if (result == VK_SUCCESS &&
            family.queueCount > 0 &&
            presentSupported) {
            indices.present = i;
        }

        if (indices.isComplete()) {
            break;
        }
    }

    return indices;
}

bool Device::get_physical() {
    unsigned int deviceCount = 0;
    VkResult result = vkEnumeratePhysicalDevices(
        instance,
        &deviceCount,
        nullptr
    );
    
    if (result != VK_SUCCESS) {
        Log::error() << "vkEnumeratePhysicalDevices returned " << vk_result_to_string(result);
        return false;
    } else if (deviceCount == 0) {
        Log::error() << "No Vulkan devices found";
        return false;
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    result = vkEnumeratePhysicalDevices(
        instance,
        &deviceCount,
        devices.data()
    );

    if (result != VK_SUCCESS) {
        Log::error() << "vkEnumeratePhysicalDevices returned " << vk_result_to_string(result);
        return false;
    }

    int maxScore = 0;

    for (auto dev : devices) {
        int score = device_score(dev);
        if (score == 0)
            continue;

        if (maxScore <= score) {
            phys = dev;
            maxScore = score;
        }
    }

    if (maxScore == 0) {
        Log::error() << "No suitable device found";
        return false;
    }

    Log::info() << "Selected device with score " << maxScore;

    queueFamilies = get_device_queues(phys);

    return true;
}

int Device::device_score(VkPhysicalDevice device) {
    VkPhysicalDeviceProperties properties{};

    vkGetPhysicalDeviceProperties(
        device,
        &properties
    );

    int score = 0;

    // A very naive rate, that selects device by the type, but it's usually enough

    std::string type;
    switch (properties.deviceType) {
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
            type = "GPU";
            score += 4;
            break;
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
            type = "iGPU";
            score += 3;
            break;
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
            type = "vGPU";
            score += 2;
            break;
        case VK_PHYSICAL_DEVICE_TYPE_CPU:
            type = "Software Vulkan";
            score += 1;
            break;
        default:
            type = "Unknown device";
            break;
    }

    // Check extensions
    uint32_t count = 0;

    VkResult result = vkEnumerateDeviceExtensionProperties(
        device,
        nullptr,
        &count,
        nullptr
    );

    if (result != VK_SUCCESS) {
        Log::error() << "vkEnumerateDeviceExtensionProperties returned " << vk_result_to_string(result);
        return 0;
    }

    std::vector<VkExtensionProperties> availableExtensions(count);

    result = vkEnumerateDeviceExtensionProperties(
        device,
        nullptr,
        &count,
        availableExtensions.data()
    );

    if (result != VK_SUCCESS) {
        Log::error() << "vkEnumerateDeviceExtensionProperties returned " << vk_result_to_string(result);
        return 0;
    }

    Log::info() << type << ":\n  " << properties.deviceName << "\n  Vulkan "
                << VK_VERSION_MAJOR(properties.apiVersion) << "."
                << VK_VERSION_MINOR(properties.apiVersion);
    
    std::vector<const char*> missing;

    for (auto extension : extensions) {
        bool matched = false;
        for (const auto& vkExt : availableExtensions) {
            if (strcmp(extension, vkExt.extensionName) == 0) {
                Log::info() << "Device matched extension: " << extension;
                matched = true;
            }
        }

        if (!matched) {
            missing.push_back(extension);
        }
    }

    if (!missing.empty()) {
        std::stringstream extensionsLog;
        for (auto extension : missing) {
            extensionsLog << "  " << extension << "\n";
        }
        std::string log = extensionsLog.str();
        log.pop_back(); // trim trailing newline

        Log::error() << "Device doesn't support these extensions:\n" << log;
        return 0;
    }

    // Check presentation to surface support
    QueueFamilyIndices indices = get_device_queues(device);

    if (!indices.isComplete()) {
        Log::error() << "Device doesn't support needed surface";
        return 0;
    }

    Log::info() << "Device score: " << score;

    return score;
}

bool Device::create_logical() {
    std::set<uint32_t> uniqueQueueFamilies = {
        queueFamilies.graphics,
        queueFamilies.present
    };

    float queuePriority = 1.0f;

    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;

    for (uint32_t family : uniqueQueueFamilies) {
        VkDeviceQueueCreateInfo queueInfo{
            VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO
        };

        queueInfo.queueFamilyIndex = family;
        queueInfo.queueCount = 1;
        queueInfo.pQueuePriorities = &queuePriority;

        queueCreateInfos.push_back(queueInfo);
    }

    VkDeviceCreateInfo deviceInfo{
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size()),
        .pQueueCreateInfos = queueCreateInfos.data(),
        .enabledExtensionCount = static_cast<uint32_t>(extensions.size()),
        .ppEnabledExtensionNames = extensions.data()
    };

    VkResult result = vkCreateDevice(phys, &deviceInfo, nullptr, &device);

    if (result != VK_SUCCESS) {
        Log::error() << "vkCreateDevice returned " << vk_result_to_string(result);
        return false;
    }

    return true;
}

void Device::get_queues() {
    vkGetDeviceQueue(device, queueFamilies.graphics, 0, &graphicsQueue);
    vkGetDeviceQueue(device, queueFamilies.present, 0, &presentQueue);
}

}