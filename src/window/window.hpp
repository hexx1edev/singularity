#ifndef SINGULARITY_WINDOW_HPP
#define SINGULARITY_WINDOW_HPP

#include <cstdint>
#include <string>
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

namespace singularity {

class Window {
public:
    Window();
    ~Window();

    bool init(const std::string& title, int width, int height, bool fullscreen, bool isOpenGL = false);
    void destroy();

    static void poll_events();
    void swap_buffers();

    static double get_time();
    bool should_close();
    
    GLFWwindow* get_window();

    static bool is_vk_supported();
    static const char** get_vk_extensions(uint32_t* extensionCount);
    VkResult create_vk_surface(VkInstance instance, VkSurfaceKHR* surface);

private:
    GLFWwindow* window;
};

}

#endif // SINGULARITY_WINDOW_HPP