#ifndef TASY_INPUT_HPP
#define TASY_INPUT_HPP

#include <cstdint>
#include <SDL3/SDL.h>
#include <bitset>
#include <array>
#include <windows.h>
#include <tasy_rect.hpp>
#include <tasy_button.hpp>

namespace tasy {
    struct input{
        SDL_Window* win = nullptr;

        enum Key : uint16_t {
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
            RControl = SDL_SCANCODE_RCTRL
        
            // Iteration and size
            // Count
        };

        enum mouse_button : uint8_t
        {
            Mouse_L = 0, // Left click
            Mouse_M = 1, // Middle (wheel)
            Mouse_R = 2, // Right click
            Mouse_X1 = 3, // Side button 1
            Mouse_X2 = 4  // Side button 2
        };

        // Forward declaration for mouse position
        struct screen_position
        {
            int x;
            int y;
        };
        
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
        bool get_mouse(mouse_button button);
        /**
         * Gets button when pressed. Once per frame
         * True if button found, false if not
        */
        bool get_mouse_down(mouse_button button);
        /**
         * Gets button when released. Once per frame
         * True if button found, false if not
        */
        bool get_mouse_up(mouse_button button);
        /**
         * Gets current mouse position
        */
        screen_position get_mouse_position(void);     
        /**
         * Gets difference between current mouse position and previous mouse position
        */
        screen_position get_mouse_delta(void); 

        /**
         * Gets if player wants to close the game by input
        */
        bool demands_close();

        /**
         * Checks if mouse pointer is inside rect of a button
        */
        bool is_inside_rect(const rect& rect, int screen_w, int screen_h);


        //void update_all_buttons(tasy::ecs& ecs, int screen_w, int screen_h);
        /**
        * Updates button state, regarding mouse position
        */
        void update_button(button& button, const rect& r, int screen_w, int screen_h);


    private:
        bool input_requested_close = false;

		// FIXME: this should be checked exhaustively against all values of SDL_Scancode and input::Key, but for now we will assume that 256 is enough to cover all keys
        std::bitset<256> current_frame;
        std::bitset<256> previous_frame;

        std::array<uint8_t, 5> mouseButtons = {0};
        std::array<uint8_t, 5> mouseLastButtons = {0};

        screen_position mousePos = {0,0};
        screen_position mouseLastPos = {0,0};
        uint8_t map_mouse_button(uint8_t mouseButton);
        Key map_keyboard(SDL_Scancode scancode);
    };
}

#endif
