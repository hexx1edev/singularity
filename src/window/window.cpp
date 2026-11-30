#include "window.hpp"
#include <GLFW/glfw3.h>

namespace singularity {

Window::Window() : window(nullptr) {}
Window::~Window() {}

bool Window::init(const std::string& title, int width, int height, bool fullscreen) {
    glfwInit();

    // We'll create an OpenGL context even if Vulkan is used, it costs us nothing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, false);

    GLFWmonitor* mon = fullscreen ? glfwGetPrimaryMonitor() : nullptr;

    GLFWwindow* win = glfwCreateWindow(width, height, title.c_str(), mon, nullptr);
    if (!win) {
        return false;
    }

    glfwMakeContextCurrent(win);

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

}