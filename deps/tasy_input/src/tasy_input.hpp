#ifndef TASY_INPUT_HPP
#define TASY_INPUT_HPP

#include <cstdint>

// Forward declaration for keyboard
enum Key : uint16_t
{
    Invalid = 0,

    // Leters
    A, B, C, D, E, F, G,
    H, I, J, K, L, M, N,
    O, P, Q, R, S, T, U,
    V, W, X, Y, Z,

    // Numbers
    Num0, Num1, Num2, Num3, Num4,
    Num5, Num6, Num7, Num8, Num9,

    // Arrows
    Up,
    Down,
    Left,
    Right,

    // Functions
    F1, F2, F3, F4, F5, F6,
    F7, F8, F9, F10, F11, F12,

    // Special
    Esc,
    Space,
    Enter,
    LControl,
    RControl,

    // Iteration and size
    Count
};

namespace tasy {

    // Forward declaration for mouse position
    struct Vector2
    {
        int x;
        int y;
    };
    
    /**
     * Initializes input
    */
    void init_input(void);
    /**
     * Updates input once per frame
    */
    void update_input(void);

    // KEYBOARD RELATED METHODS

    /**
     * Gets key while pressed.
     * True if key found, false if not
    */
    bool get_key(Key key);    
    /**
     * Gets key when pressed. Once per frame
     * True if key found, false if not
    */
    bool get_key_down(Key key);    
    /**
     * Gets key when released. Once per frame
     * True if key found, false if not
    */
    bool get_key_up(Key key);

    // MOUSE RELATED METHODS

    /**
     * Gets button while pressed
     * True if button found, false if not
    */
    bool get_mouse(uint8_t button);    
    /**
     * Gets button when pressed. Once per frame
     * True if button found, false if not
    */
    bool get_mouse_down(uint8_t button); 
    /**
     * Gets button when released. Once per frame
     * True if button found, false if not
    */
    bool get_mouse_up(uint8_t button); 
    /**
     * Gets current mouse position
    */
    Vector2 get_mouse_position(void);     
    /**
     * Gets difference between current mouse position and previous mouse position
    */
    Vector2 get_mouse_delta(void); 
}

#endif
