#ifndef SINGULARITY_SWAPCHAIN_HPP
#define SINGULARITY_SWAPCHAIN_HPP

#include <vulkan/vulkan.h>
#include <render/vulkan/device.hpp>
#include <vector>

namespace singularity {

class Swapchain {
public:
    Swapchain();
    ~Swapchain();

    bool init(VkInstance instance, VkSurfaceKHR surface, Device* device, bool useVSync = false);
    void destroy();

private:
    bool create_swapchain();
    bool get_images();

    VkSurfaceFormatKHR choose_surface_format(const std::vector<VkSurfaceFormatKHR>& formats);
    VkPresentModeKHR choose_present_mode(const std::vector<VkPresentModeKHR>& modes);

    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    VkSurfaceFormatKHR format {};
    VkPresentModeKHR presentMode {};
    VkExtent2D extent {};
    Device* device;

    uint32_t indices[2];

    bool useVSync = false;

    std::vector<VkImage> images;
    std::vector<VkImageView> imageViews;
};

}

#endif // SINGULARITY_SWAPCHAIN_HPP