#ifndef SINGULARITY_DEVICE_HPP
#define SINGULARITY_DEVICE_HPP

#include <vulkan/vulkan.h>
#include <vector>

namespace singularity {

struct QueueFamilyIndices {
    uint32_t graphics = UINT32_MAX;
    uint32_t present = UINT32_MAX;

    bool isComplete() const {
        return graphics != UINT32_MAX && present != UINT32_MAX;
    }
};

class Device {
public:
    Device();
    ~Device();

    bool init(VkInstance instance, VkSurfaceKHR surface, const std::vector<const char*>& extensions);
    void destroy();

    void wait_idle();
    VkPhysicalDevice get_phys();
    VkDevice get_device();
    QueueFamilyIndices get_families();

private:
    bool get_physical();
    bool create_logical();
    void get_queues();
    int device_score(VkPhysicalDevice device);
    QueueFamilyIndices get_device_queues(VkPhysicalDevice device);

    VkInstance instance = VK_NULL_HANDLE;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    VkPhysicalDevice phys = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;

    VkQueue graphicsQueue = VK_NULL_HANDLE;
    VkQueue presentQueue = VK_NULL_HANDLE;

    QueueFamilyIndices queueFamilies;

    std::vector<const char*> extensions;
};

}

#endif // SINGULARITY_DEVICE_HPP