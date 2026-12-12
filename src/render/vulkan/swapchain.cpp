#include "swapchain.hpp"
#include <vulkan/vulkan.h>
#include <render/vulkan/device.hpp>
#include <render/vulkan/util.hpp>
#include <util/logger.hpp>
#include <algorithm>

namespace singularity {

Swapchain::Swapchain() {}
Swapchain::~Swapchain() {}

bool Swapchain::init(VkInstance instance, VkSurfaceKHR surface, Device* device, bool useVSync) {
    this->instance = instance;
    this->surface = surface;
    this->device = device;
    this->useVSync = useVSync;

    if (!create_swapchain()) {
        Log::error() << "Failed to create Vulkan swapchain";
        return false;
    }

    if (!get_images()) {
        Log::error() << "Failed to get swapchain images";
        return false;
    }

    return true;
}

bool Swapchain::create_swapchain() {
    VkSurfaceCapabilitiesKHR capabilities {};
    VkResult result = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
        device->get_phys(),
        surface,
        &capabilities
    );

    VK_HANDLE_ERROR(result, vkGetPhysicalDeviceSurfaceCapabilitiesKHR, false);

    uint32_t formatCount = 0;

    vkGetPhysicalDeviceSurfaceFormatsKHR(device->get_phys(), surface, &formatCount, nullptr);

    VK_HANDLE_ERROR(result, vkGetPhysicalDeviceSurfaceFormatsKHR, false);

    if (formatCount == 0) {
        Log::error() << "No surface formats available";
        return false;
    }

    std::vector<VkSurfaceFormatKHR> formats(formatCount);

    result = vkGetPhysicalDeviceSurfaceFormatsKHR(
        device->get_phys(),
        surface,
        &formatCount,
        formats.data()
    );

    VK_HANDLE_ERROR(result, vkGetPhysicalDeviceSurfaceFormatsKHR, false);

    format = choose_surface_format(formats);

    uint32_t modeCount = 0;

    result = vkGetPhysicalDeviceSurfacePresentModesKHR(
        device->get_phys(),
        surface,
        &modeCount,
        nullptr
    );

    VK_HANDLE_ERROR(result, vkGetPhysicalDeviceSurfacePresentModesKHR, false);

    if (modeCount == 0) {
        Log::error() << "No surface present modes available";
        return false;
    }

    std::vector<VkPresentModeKHR> modes(modeCount);

    result = vkGetPhysicalDeviceSurfacePresentModesKHR(
        device->get_phys(),
        surface,
        &modeCount,
        modes.data()
    );

    VK_HANDLE_ERROR(result, vkGetPhysicalDeviceSurfacePresentModesKHR, false);

    VkPresentModeKHR presentMode = choose_present_mode(modes);

    if (capabilities.currentExtent.width != UINT32_MAX) {
        extent = capabilities.currentExtent;
    } else {
        extent.width = std::clamp(
            extent.width,
            capabilities.minImageExtent.width,
            capabilities.maxImageExtent.width
        );

        extent.height = std::clamp(
            extent.height,
            capabilities.minImageExtent.height,
            capabilities.maxImageExtent.height
        );
    }

    uint32_t imageCount = capabilities.minImageCount + 1;

    if (capabilities.maxImageCount > 0 &&
        imageCount > capabilities.maxImageCount) {
        imageCount = capabilities.maxImageCount;
    }

    VkSwapchainCreateInfoKHR createInfo {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = imageCount,
        .imageFormat = format.format,
        .imageColorSpace = format.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .preTransform = capabilities.currentTransform,
// TODO: implement a composite alpha choosing algorithm
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = presentMode,
        .clipped = true,
        .oldSwapchain = swapchain
    };

    QueueFamilyIndices queueFamilies = device->get_families();

    indices[0] = queueFamilies.graphics;
    indices[1] = queueFamilies.present;

    if (queueFamilies.graphics != queueFamilies.present) {
        createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;

        createInfo.queueFamilyIndexCount = 2;
        createInfo.pQueueFamilyIndices = indices;
    } else {
        createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
    }

    result = vkCreateSwapchainKHR(
        device->get_device(),
        &createInfo,
        nullptr,
        &swapchain
    );

    VK_HANDLE_ERROR(result, vkCreateSwapchainKHR, false);

    Log::info() << "Vulkan swapchain is created";

    return true;
}

bool Swapchain::get_images() {
    uint32_t count = 0;

    VkResult result = vkGetSwapchainImagesKHR(
        device->get_device(),
        swapchain,
        &count,
        nullptr
    );

    VK_HANDLE_ERROR(result, vkGetSwapchainImagesKHR, false);

    if (count == 0) {
        Log::error() << "vkGetSwapchainImagesKHR returned no images";
        return false;
    }

    images.resize(count);

    result = vkGetSwapchainImagesKHR(
        device->get_device(),
        swapchain,
        &count,
        images.data()
    );

    VK_HANDLE_ERROR(result, vkGetSwapchainImagesKHR, false);

    imageViews.resize(images.size());

    for (size_t i = 0; i < images.size(); ++i) {
        VkImageViewCreateInfo info{
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = images[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = format.format,
            .components = {
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY,
                VK_COMPONENT_SWIZZLE_IDENTITY
            },
            .subresourceRange = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1
            }
        };

        result = vkCreateImageView(
            device->get_device(),
            &info,
            nullptr,
            &imageViews[i]
        );

        VK_HANDLE_ERROR(result, vkCreateImageView, false);
    }

    Log::info() << "Acquired " << count << " swapchain images";
    
    return true;
}

void Swapchain::destroy() {
    for (auto view : imageViews) {
        if (view != VK_NULL_HANDLE) {
            vkDestroyImageView(device->get_device(), view, nullptr);
        }
    }

    imageViews.clear();
    images.clear();

    if (swapchain != VK_NULL_HANDLE) {
        vkDestroySwapchainKHR(device->get_device(), swapchain, nullptr);
        swapchain = VK_NULL_HANDLE;
    } else {
        Log::error() << "Swapchain is null";
        return;
    }

    Log::info() << "Swapchain destroyed";
}

VkSurfaceFormatKHR Swapchain::choose_surface_format(const std::vector<VkSurfaceFormatKHR>& formats) {
    for (const auto& format : formats) {
        if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
            return format;
    }

    return formats.front();
}

VkPresentModeKHR Swapchain::choose_present_mode(const std::vector<VkPresentModeKHR>& modes) {
    for (auto mode : modes) {
        if (!useVSync && mode == VK_PRESENT_MODE_IMMEDIATE_KHR) {
            Log::info() << "Immediate present mode found";
            return mode;
        }
    }

    for (auto mode : modes) {
        if (mode == VK_PRESENT_MODE_MAILBOX_KHR) {
            Log::info() << "Mailbox present mode found";
            return mode;
        }
    }

    // FIFO is a fallback, that uses VSync but has high latency, is always supported
    return VK_PRESENT_MODE_FIFO_KHR;
}

}