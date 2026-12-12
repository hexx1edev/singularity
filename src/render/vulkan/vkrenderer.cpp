#include "vkrenderer.hpp"
#include <util/logger.hpp>
#include <vulkan/vulkan.h>
#include <util/info.hpp>
#include <render/vulkan/util.hpp>

namespace singularity {

VkRenderer::VkRenderer() {}
VkRenderer::~VkRenderer() {}

bool VkRenderer::init(Window* window) {
    if (!create_instance(window)) {
        Log::error() << "Failed to create Vulkan instance";
        return false;
    }

    if (!create_surface(window)) {
        Log::error() << "Failed to create Vulkan surface";
        return false;
    }

    if (!device.init(instance, surface, {"VK_KHR_swapchain", "VK_KHR_dynamic_rendering"})) {
        Log::error() << "Failed to init Vulkan device";
        return false;
    }

    if (!swapchain.init(instance, surface, &device)) {
        Log::error() << "Failed to create Vulkan swapchain";
        return false;
    }

    Log::info() << "Vulkan init done!";
    
    return true;
}

void VkRenderer::destroy() {
    device.wait_idle();

    swapchain.destroy();
    device.destroy();

    if (surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(instance, surface, nullptr);
        surface = VK_NULL_HANDLE;

        Log::info() << "Vulkan surface destroyed";
    } else {
        Log::error() << "Vulkan surface is null";
        return;
    }

    if (instance != VK_NULL_HANDLE) {
        vkDestroyInstance(instance, nullptr);
        instance = VK_NULL_HANDLE;

        Log::info() << "Vulkan instance destroyed";
    } else {
        Log::error() << "Vulkan instance is null";
        return;
    }

    Log::info() << "Vulkan renderer destroyed";
}

bool VkRenderer::create_instance(Window* window) {
    VkApplicationInfo info {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = APP_NAME,
        .applicationVersion = VK_MAKE_VERSION(APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH),
        .pEngineName = APP_NAME,
        .engineVersion = VK_MAKE_VERSION(APP_VERSION_MAJOR, APP_VERSION_MINOR, APP_VERSION_PATCH),
        .apiVersion = VK_API_VERSION_1_4
    };

    uint32_t extensionCount = 0;
    const char** extensions = Window::get_vk_extensions(&extensionCount);

    if (extensionCount == 0 || !extensions) {
        Log::error() << "Failed to get platform-specific Vulkan extensions";
        return false;
    }

    VkInstanceCreateInfo createInfo {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &info,
        .enabledLayerCount = 0,
        .enabledExtensionCount = extensionCount,
        .ppEnabledExtensionNames = extensions
    };

    VkResult result = vkCreateInstance(&createInfo, nullptr, &instance);

    VK_HANDLE_ERROR(result, vkCreateInstance, false);

    Log::info() << "Vulkan instance version 1.4 is created";

    return true;
}

bool VkRenderer::create_surface(Window* window) {
    VkResult result = window->create_vk_surface(instance, &surface);
    
    if (result != VK_SUCCESS) {
        Log::error() << "Create Vulkan surface returned " << vk_result_to_string(result);
        return false;
    }

    Log::info() << "Vulkan window surface is created";

    return true;
}

}