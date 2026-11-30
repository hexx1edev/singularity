#ifndef SINGULARITY_EVENTS_HPP
#define SINGULARITY_EVENTS_HPP

#include <window/keycode.hpp>

namespace singularity {

/// @brief Posted when window is being closed.
struct WindowCloseEvent {};

/// @brief Posted when a key is pressed or released.
struct KeyEvent {
    /// @brief The keycode of key, that was pressed.
    KeyCode key;

    /// @brief True if key is pressed, false if released.
    bool isPressed;
};

/// @brief Posted when a mouse button is pressed or released.
struct MouseEvent {
    /// @brief The number of buttpn, that was pressed.
    int button;

    /// @brief True if button is pressed, false if released.
    bool isPressed;
};

}

#endif // SINGULARITY_EVENTS_HPP