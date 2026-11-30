#ifndef SINGULARITY_WINDOW_HPP
#define SINGULARITY_WINDOW_HPP

#include <string>

class GLFWwindow;

namespace singularity {

class Window {
public:
    Window();
    ~Window();

    bool init(const std::string& title, int width, int height, bool fullscreen);
    void destroy();

    static void poll_events();
    void swap_buffers();

    static double get_time();
    bool should_close();
    
    GLFWwindow* get_window();

private:
    GLFWwindow* window;
};

}

#endif // SINGULARITY_WINDOW_HPP