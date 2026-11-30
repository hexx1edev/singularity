#include "input.hpp"
#include <window/events.hpp>
#include <GLFW/glfw3.h>
#include <window/keycode.hpp>

namespace singularity {

static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Input* input = (Input*) glfwGetWindowUserPointer(window);
    if (!input) return;

    input->_on_key(key, action == GLFW_PRESS);
}

static void mouse_callback(GLFWwindow* window, int button, int action, int mods) {
    Input* input = (Input*) glfwGetWindowUserPointer(window);
    if (!input) return;

    input->_on_mouse(button, action == GLFW_PRESS);
}

Input::Input() {}
Input::~Input() {}

bool Input::init(Window& _window, EventBus& _bus) {
    window = _window.get_window();
    bus = &_bus;
    
    glfwSetWindowUserPointer(window, this);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_callback);

    return true;
}

void Input::destroy() {
    if (!window) return;

    if (glfwGetWindowUserPointer(window) == this)
        glfwSetWindowUserPointer(window, nullptr);
}

void Input::pre_update() {
    prevKeys = keys;
    prevButtons = buttons;
    keys.reset();
    buttons.reset();

    glfwPollEvents();
}

void Input::update() {
    if (!window || !bus) return;

    WindowCloseEvent e;

    if (glfwWindowShouldClose(window)) bus->post(e);
}

void Input::_on_key(int key, bool pressed) {
    if (!window || !bus) return;

    KeyCode kc = from_glfw_keycode(key);
    KeyEvent e {
        kc,
        pressed
    };

    bus->post(e);
    keys.set(key);
}

void Input::_on_mouse(int button, bool pressed) {
    if (!window || !bus) return;

    MouseEvent e {
        button,
        pressed
    };

    bus->post(e);
    buttons.set(button);
}

}