#ifndef SINGULARITY_KEYCODE_HPP
#define SINGULARITY_KEYCODE_HPP

namespace singularity {

/// @brief An enum of all supported keyboard keys with values matching their GLFW equivalents.
enum class KeyCode : int {
    Unknown = -1,

    // Printable keys
    Space = 32,
    Apostrophe = 39,    /* ' */
    Comma = 44,         /* , */
    Minus = 45,         /* - */
    Period = 46,        /* . */
    Slash = 47,         /* / */

    D0 = 48,
    D1 = 49,
    D2 = 50,
    D3 = 51,
    D4 = 52,
    D5 = 53,
    D6 = 54,
    D7 = 55,
    D8 = 56,
    D9 = 57,

    Semicolon = 59,     /* ; */
    Equal = 61,         /* = */

    A = 65,
    B = 66,
    C = 67,
    D = 68,
    E = 69,
    F = 70,
    G = 71,
    H = 72,
    I = 73,
    J = 74,
    K = 75,
    L = 76,
    M = 77,
    N = 78,
    O = 79,
    P = 80,
    Q = 81,
    R = 82,
    S = 83,
    T = 84,
    U = 85,
    V = 86,
    W = 87,
    X = 88,
    Y = 89,
    Z = 90,

    LeftBracket = 91,   /* [ */
    Backslash = 92,     /* \ */
    RightBracket = 93,  /* ] */
    GraveAccent = 96,   /* ` */

    // Function & navigation keys
    Escape = 256,
    Enter = 257,
    Tab = 258,
    Backspace = 259,
    Insert = 260,
    Delete = 261,
    Right = 262,
    Left = 263,
    Down = 264,
    Up = 265,
    PageUp = 266,
    PageDown = 267,
    Home = 268,
    End = 269,
    CapsLock = 280,
    ScrollLock = 281,
    NumLock = 282,
    PrintScreen = 283,
    Pause = 284,

    // Function keys (F1 - F12)
    F1 = 290,
    F2 = 291,
    F3 = 292,
    F4 = 293,
    F5 = 294,
    F6 = 295,
    F7 = 296,
    F8 = 297,
    F9 = 298,
    F10 = 299,
    F11 = 300,
    F12 = 301,

    // Keypad keys
    KP0 = 320,
    KP1 = 321,
    KP2 = 322,
    KP3 = 323,
    KP4 = 324,
    KP5 = 325,
    KP6 = 326,
    KP7 = 327,
    KP8 = 328,
    KP9 = 329,
    KPDecimal = 330,
    KPDivide = 331,
    KPMultiply = 332,
    KPSubtract = 333,
    KPAdd = 334,
    KPEnter = 335,
    KPEqual = 336,

    // Modifier keys
    LeftShift = 340,
    LeftControl = 341,
    LeftAlt = 342,
    LeftSuper = 343,
    RightShift = 344,
    RightControl = 345,
    RightAlt = 346,
    RightSuper = 347,
    Menu = 348,

    // Common aliases
    Num0 = D0,
    Num1 = D1,
    Num2 = D2,
    Num3 = D3,
    Num4 = D4,
    Num5 = D5,
    Num6 = D6,
    Num7 = D7,
    Num8 = D8,
    Num9 = D9,

    Key0 = D0,
    Key1 = D1,
    Key2 = D2,
    Key3 = D3,
    Key4 = D4,
    Key5 = D5,
    Key6 = D6,
    Key7 = D7,
    Key8 = D8,
    Key9 = D9,

    Esc = Escape,
    Return = Enter,
    LeftCtrl = LeftControl,
    RightCtrl = RightControl
};

/// @brief Checks whether a raw GLFW keycode integer maps to a known KeyCode.
constexpr bool is_valid_glfw_keycode(int keycode) noexcept {
    switch (keycode) {
        case static_cast<int>(KeyCode::Space):
        case static_cast<int>(KeyCode::Apostrophe):
        case static_cast<int>(KeyCode::Comma):
        case static_cast<int>(KeyCode::Minus):
        case static_cast<int>(KeyCode::Period):
        case static_cast<int>(KeyCode::Slash):
        case static_cast<int>(KeyCode::D0):
        case static_cast<int>(KeyCode::D1):
        case static_cast<int>(KeyCode::D2):
        case static_cast<int>(KeyCode::D3):
        case static_cast<int>(KeyCode::D4):
        case static_cast<int>(KeyCode::D5):
        case static_cast<int>(KeyCode::D6):
        case static_cast<int>(KeyCode::D7):
        case static_cast<int>(KeyCode::D8):
        case static_cast<int>(KeyCode::D9):
        case static_cast<int>(KeyCode::Semicolon):
        case static_cast<int>(KeyCode::Equal):
        case static_cast<int>(KeyCode::A):
        case static_cast<int>(KeyCode::B):
        case static_cast<int>(KeyCode::C):
        case static_cast<int>(KeyCode::D):
        case static_cast<int>(KeyCode::E):
        case static_cast<int>(KeyCode::F):
        case static_cast<int>(KeyCode::G):
        case static_cast<int>(KeyCode::H):
        case static_cast<int>(KeyCode::I):
        case static_cast<int>(KeyCode::J):
        case static_cast<int>(KeyCode::K):
        case static_cast<int>(KeyCode::L):
        case static_cast<int>(KeyCode::M):
        case static_cast<int>(KeyCode::N):
        case static_cast<int>(KeyCode::O):
        case static_cast<int>(KeyCode::P):
        case static_cast<int>(KeyCode::Q):
        case static_cast<int>(KeyCode::R):
        case static_cast<int>(KeyCode::S):
        case static_cast<int>(KeyCode::T):
        case static_cast<int>(KeyCode::U):
        case static_cast<int>(KeyCode::V):
        case static_cast<int>(KeyCode::W):
        case static_cast<int>(KeyCode::X):
        case static_cast<int>(KeyCode::Y):
        case static_cast<int>(KeyCode::Z):
        case static_cast<int>(KeyCode::LeftBracket):
        case static_cast<int>(KeyCode::Backslash):
        case static_cast<int>(KeyCode::RightBracket):
        case static_cast<int>(KeyCode::GraveAccent):
        case static_cast<int>(KeyCode::Escape):
        case static_cast<int>(KeyCode::Enter):
        case static_cast<int>(KeyCode::Tab):
        case static_cast<int>(KeyCode::Backspace):
        case static_cast<int>(KeyCode::Insert):
        case static_cast<int>(KeyCode::Delete):
        case static_cast<int>(KeyCode::Right):
        case static_cast<int>(KeyCode::Left):
        case static_cast<int>(KeyCode::Down):
        case static_cast<int>(KeyCode::Up):
        case static_cast<int>(KeyCode::PageUp):
        case static_cast<int>(KeyCode::PageDown):
        case static_cast<int>(KeyCode::Home):
        case static_cast<int>(KeyCode::End):
        case static_cast<int>(KeyCode::CapsLock):
        case static_cast<int>(KeyCode::ScrollLock):
        case static_cast<int>(KeyCode::NumLock):
        case static_cast<int>(KeyCode::PrintScreen):
        case static_cast<int>(KeyCode::Pause):
        case static_cast<int>(KeyCode::F1):
        case static_cast<int>(KeyCode::F2):
        case static_cast<int>(KeyCode::F3):
        case static_cast<int>(KeyCode::F4):
        case static_cast<int>(KeyCode::F5):
        case static_cast<int>(KeyCode::F6):
        case static_cast<int>(KeyCode::F7):
        case static_cast<int>(KeyCode::F8):
        case static_cast<int>(KeyCode::F9):
        case static_cast<int>(KeyCode::F10):
        case static_cast<int>(KeyCode::F11):
        case static_cast<int>(KeyCode::F12):
        case static_cast<int>(KeyCode::KP0):
        case static_cast<int>(KeyCode::KP1):
        case static_cast<int>(KeyCode::KP2):
        case static_cast<int>(KeyCode::KP3):
        case static_cast<int>(KeyCode::KP4):
        case static_cast<int>(KeyCode::KP5):
        case static_cast<int>(KeyCode::KP6):
        case static_cast<int>(KeyCode::KP7):
        case static_cast<int>(KeyCode::KP8):
        case static_cast<int>(KeyCode::KP9):
        case static_cast<int>(KeyCode::KPDecimal):
        case static_cast<int>(KeyCode::KPDivide):
        case static_cast<int>(KeyCode::KPMultiply):
        case static_cast<int>(KeyCode::KPSubtract):
        case static_cast<int>(KeyCode::KPAdd):
        case static_cast<int>(KeyCode::KPEnter):
        case static_cast<int>(KeyCode::KPEqual):
        case static_cast<int>(KeyCode::LeftShift):
        case static_cast<int>(KeyCode::LeftControl):
        case static_cast<int>(KeyCode::LeftAlt):
        case static_cast<int>(KeyCode::LeftSuper):
        case static_cast<int>(KeyCode::RightShift):
        case static_cast<int>(KeyCode::RightControl):
        case static_cast<int>(KeyCode::RightAlt):
        case static_cast<int>(KeyCode::RightSuper):
        case static_cast<int>(KeyCode::Menu):
            return true;
        default:
            return false;
    }
}

/// @brief Converts a GLFW keycode integer to KeyCode.
constexpr KeyCode from_glfw_keycode(int keycode) noexcept {
    return is_valid_glfw_keycode(keycode) ? static_cast<KeyCode>(keycode) : KeyCode::Unknown;
}

/// @brief Converts a KeyCode to its GLFW integer equivalent.
constexpr int to_glfw_keycode(KeyCode keycode) noexcept {
    const int value = static_cast<int>(keycode);
    return is_valid_glfw_keycode(value) ? value : static_cast<int>(KeyCode::Unknown);
}

/// @brief Converts a GLFW keycode integer to KeyCode.
constexpr KeyCode from_glfw(int keycode) noexcept {
    return from_glfw_keycode(keycode);
}

/// @brief Converts a KeyCode to its GLFW integer equivalent.
constexpr int to_glfw(KeyCode keycode) noexcept {
    return to_glfw_keycode(keycode);
}

}

#endif // SINGULARITY_KEYCODE_HPP
