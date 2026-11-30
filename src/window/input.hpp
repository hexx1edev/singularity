#ifndef SINGULARITY_INPUT_HPP
#define SINGULARITY_INPUT_HPP

#include <window/window.hpp>
#include <event/eventbus.hpp>
#include <bitset>

class GLFWwindow;

namespace singularity {

class Input {
public:
    Input();
    ~Input();

    bool init(Window& window, EventBus& bus);
    void destroy();

    void pre_update();
    void update();

    void _on_key(int key, bool pressed);
    void _on_mouse(int button, bool pressed);

private:
    std::bitset<1024> keys;
    std::bitset<1024> prevKeys;
    std::bitset<32> buttons;
    std::bitset<32> prevButtons;

    GLFWwindow* window;
    EventBus* bus;
};

}

#endif // SINGULARITY_INPUT_HPP