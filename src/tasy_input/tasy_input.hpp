#ifndef TASY_INPUT_HPP
#define TASY_INPUT_HPP

#include <cstdint>
#include <SDL3/SDL.h>
#include <bitset>
#include <array>
#include <tasy_rect.hpp>
#include <tasy_button.hpp>
#include <memory>
#include <utility>


#ifndef _WINDEF_
struct HINSTANCE__;
using HINSTANCE = HINSTANCE__*;

struct HWND__;
using HWND = HWND__*;
#endif


namespace tasy {
    struct input{
        enum Key : uint8_t {
            Invalid = SDL_SCANCODE_UNKNOWN,
        
            // Leters
            A = SDL_SCANCODE_A,
            B = SDL_SCANCODE_B,
            C = SDL_SCANCODE_C,
            D = SDL_SCANCODE_D,
            E = SDL_SCANCODE_E,
            F = SDL_SCANCODE_F,
            G = SDL_SCANCODE_G,
            H = SDL_SCANCODE_H,
            I = SDL_SCANCODE_I,
            J = SDL_SCANCODE_J,
            K = SDL_SCANCODE_K,
            L = SDL_SCANCODE_L,
            M = SDL_SCANCODE_M,
            N = SDL_SCANCODE_N,
            O = SDL_SCANCODE_O,
            P = SDL_SCANCODE_P,
            Q = SDL_SCANCODE_Q,
            R = SDL_SCANCODE_R,
            S = SDL_SCANCODE_S,
            T = SDL_SCANCODE_T,
            U = SDL_SCANCODE_U,
            V = SDL_SCANCODE_V,
            W = SDL_SCANCODE_W,
            X = SDL_SCANCODE_X,
            Y = SDL_SCANCODE_Y,
            Z = SDL_SCANCODE_Z,
        
            // Numbers
            Num0 = SDL_SCANCODE_0,
            Num1 = SDL_SCANCODE_1,
            Num2 = SDL_SCANCODE_2,
            Num3 = SDL_SCANCODE_3,
            Num4 = SDL_SCANCODE_4,
            Num5 = SDL_SCANCODE_5,
            Num6 = SDL_SCANCODE_6,
            Num7 = SDL_SCANCODE_7,
            Num8 = SDL_SCANCODE_8,
            Num9 = SDL_SCANCODE_9,
        
            // Arrows
            Up = SDL_SCANCODE_UP,
            Down = SDL_SCANCODE_DOWN,
            Left = SDL_SCANCODE_LEFT,
            Right = SDL_SCANCODE_RIGHT,
        
            // Functions
            F1 = SDL_SCANCODE_F1,
            F2 = SDL_SCANCODE_F2,
            F3 = SDL_SCANCODE_F3,
            F4 = SDL_SCANCODE_F4,
            F5 = SDL_SCANCODE_F5,
            F6 = SDL_SCANCODE_F6,
            F7 = SDL_SCANCODE_F7,
            F8 = SDL_SCANCODE_F8,
            F9 = SDL_SCANCODE_F9,
            F10 = SDL_SCANCODE_F10,
            F11 = SDL_SCANCODE_F11,
            F12 = SDL_SCANCODE_F12,
        
            // Special
            Esc = SDL_SCANCODE_ESCAPE,
            Space = SDL_SCANCODE_SPACE,
            Enter = SDL_SCANCODE_RETURN,
            LControl = SDL_SCANCODE_LCTRL,
            RControl = SDL_SCANCODE_RCTRL,
        
            // Iteration and size
            KeyEnd
        };

        enum mouse_button : uint8_t
        {
            Mouse_L = 0, // Left click
            Mouse_M = 1, // Middle (wheel)
            Mouse_R = 2, // Right click
            Mouse_X1 = 3, // Side button 1
            Mouse_X2 = 4,  // Side button 2
            
            mouse_button_end
        };

		//ptrdiff_t is int64 in 64 bit systems and int32 in 32 bit systems, so it can hold any possible screen coordinate without overflow
        using screen_position = vec2<std::ptrdiff_t>;

        /**
         * Initializes input with external window
        */
        void init(HWND hwnd);
        /**
        * Initializes input with a window created internally by SDL
        */
        void init();

        /**
        * Takes a window created externally and sets it for use of tasy_input
        */
        void configure_external_window(HWND hwnd);
        /**
         * Updates input once per frame
        */
        void update(void);
        /**
        * Destroys the window  
        */
        void cleanup();

        // KEYBOARD RELATED METHODS

        /**
         * Gets key while pressed.
         * True if key found, false if not
        */
        bool get_key(Key key) const;    
        /**
         * Gets key when pressed. Once per frame
         * True if key found, false if not
        */
        bool get_key_down(Key key) const;    
        /**
         * Gets key when released. Once per frame
         * True if key found, false if not
        */
        bool get_key_up(Key key) const;

        // MOUSE RELATED METHODS

        /**
         * Gets button while pressed
         * True if button found, false if not
        */
        bool get_mouse(mouse_button button) const;
        /**
         * Gets button when pressed. Once per frame
         * True if button found, false if not
        */
        bool get_mouse_down(mouse_button button) const;
        /**
         * Gets button when released. Once per frame
         * True if button found, false if not
        */
        bool get_mouse_up(mouse_button button) const;
        /**
         * Gets current mouse position
        */
        screen_position get_mouse_position(void) const;     
        /**
         * Gets difference between current mouse position and previous mouse position
        */
        screen_position get_mouse_delta(void) const; 

        //Setters for mouse 
        /**
        * Sets current mouse position to pos
        */
        void set_mouse_position(input::screen_position pos);

        /**
        * Shows or hides the cursor
        */
        void toggle_show_cursor(bool show);

        /**
         * Gets if player wants to close the game by input
        */
        bool demands_close() const;

        /**
         * Checks if mouse pointer is inside rect of a button
        */
        bool is_inside_rect_centered(const rect_centered rectangle, const screen_position point, const screen_position screen_size) const;
        bool is_inside_rect_corner(const rect_corner rectangle, const screen_position point, const screen_position screen_size) const;


        //void update_all_buttons(tasy::ecs& ecs, int screen_w, int screen_h);
        /**
        * Updates button state, regarding mouse position
        */
        void update_button_centered(button& button, const rect_centered r, int screen_w, int screen_h) const;
        void update_button_corner(button& button, const rect_corner r, int screen_w, int screen_h) const;


    private:
        // NOTE: `SDL_Window *win` becomes `std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window`
        // `SDL_DestroyWindow` is the 'destructor' function to de-initialize the SDL_Window when the unique_ptr goes out of scope
        std::unique_ptr<SDL_Window, decltype(&SDL_DestroyWindow)> window{nullptr, &SDL_DestroyWindow};
        
        
        // NOTE: introduced `Key::KeyEnd` as the size of the bitset, and changed the underlying type of the enum to `uint8_t` to save memory, since SDL_Scancode values fit in 8 bits.
        // Before it was set to the magical number of 256, which we do not know if it fits all the keys defined in the enumeration.
		std::bitset<Key::KeyEnd> current_frame{0};
        std::bitset<Key::KeyEnd> previous_frame{0};


        // NOTE: `mouseButtons` and `mouseLastButtons` are now `std::bitset` with size `mouse_button::mouse_button_end`.
        // Before it used full uint8_t range despite only holding binary values {0, 1}. A bit(set) suffices. 
        std::bitset<mouse_button::mouse_button_end> mouseButtons{0};
        std::bitset<mouse_button::mouse_button_end> mouseLastButtons{0};
        
        screen_position mousePos = {0,0};
        screen_position mouseLastPos = {0,0};
        bool input_requested_close = false;
        
        uint8_t map_mouse_button(uint8_t mouseButton) const;
        Key map_keyboard(SDL_Scancode scancode) const;
    };
}

#endif
