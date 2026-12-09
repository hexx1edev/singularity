#include "window.hpp"
#include <util/logger.hpp>

namespace singularity {

Window::Window() : window(nullptr) {}
Window::~Window() {}

bool Window::init(const std::string& title, int width, int height, bool fullscreen, bool isOpenGL) {
    glfwInit();

    if (isOpenGL) {
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    } else {
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    }

    glfwWindowHint(GLFW_RESIZABLE, false);

    GLFWmonitor* mon = fullscreen ? glfwGetPrimaryMonitor() : nullptr;

    GLFWwindow* win = glfwCreateWindow(width, height, title.c_str(), mon, nullptr);
    if (!win) {
        return false;
    }

    if (isOpenGL) {
        glfwMakeContextCurrent(win);
    }

    window = win;

    return true;
}

void Window::destroy() {
    if (window) glfwDestroyWindow(window);
}

void Window::poll_events() {
    glfwPollEvents();
}

void Window::swap_buffers() {
    if (window) glfwSwapBuffers(window);
}

double Window::get_time() {
    return glfwGetTime();
}

bool Window::should_close() {
    if (window) return glfwWindowShouldClose(window);
    return false;
}

GLFWwindow* Window::get_window() {
    return window;
}

bool Window::is_vk_supported() {
    return glfwVulkanSupported();
}

const char** Window::get_vk_extensions(uint32_t* extensionCount) {
    return glfwGetRequiredInstanceExtensions(extensionCount);
}

VkResult Window::create_vk_surface(VkInstance instance, VkSurfaceKHR* surface) {
    return glfwCreateWindowSurface(instance, window, nullptr, surface);
}

}