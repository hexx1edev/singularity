#ifndef SINGULARITY_VKRENDERER_HPP
#define SINGULARITY_VKRENDERER_HPP

#include <window/window.hpp>
#include <vulkan/vulkan.h>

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

    bool create_instance(Window* window);
    bool create_surface(Window* window);
};

}

#endif // SINGULARITY_VKRENDERER_HPP