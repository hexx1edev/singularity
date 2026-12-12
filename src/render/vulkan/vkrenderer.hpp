#ifndef SINGULARITY_VKRENDERER_HPP
#define SINGULARITY_VKRENDERER_HPP

#include <window/window.hpp>
#include <vulkan/vulkan.h>
#include <render/vulkan/device.hpp>
#include <render/vulkan/swapchain.hpp>

namespace singularity {

class VkRenderer {
public:
    VkRenderer();
    ~VkRenderer();

    bool init(Window* window);
    void destroy();

private:
    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    Device device;
    Swapchain swapchain;

    bool create_instance(Window* window);
    bool create_surface(Window* window);
    bool init_device();
};

}

#endif // SINGULARITY_VKRENDERER_HPP