#include "tasy_input.hpp"
#include <SDL3/SDL.h>
#include <bitset>
#include <array>

namespace tasy
{

    //Sustituir por std::bitset<(uint16_t)Key::Count>
    static std::bitset<256> current_frame;
    static std::bitset<256> previous_frame;

    static std::array<uint8_t, 5> mouseButtons = {0};
    static std::array<uint8_t, 5> mouseLastButtons = {0};

    static tasy::Vector2 mousePos = {0,0};
    static tasy::Vector2 mouseLastPos = {0,0};

    static SDL_Window* win = nullptr;

    // Mapping for mouse buttons to int
    static uint8_t map_mouse_button(uint8_t mouseButton)
    {
        switch (mouseButton)
        {
            case SDL_BUTTON_LEFT: return 0;
            case SDL_BUTTON_MIDDLE: return 1;
            case SDL_BUTTON_RIGHT: return 2;
            case SDL_BUTTON_X1: return 3;
            case SDL_BUTTON_X2: return 4;
            default: return 255;
        }
    }

    // Mapping for keyboard from SDL to tasy::Key
    static Key map_keyboard(SDL_Scancode scancode)
    {
        switch (scancode)
    {
        // Leters
        case SDL_SCANCODE_A: return Key::A;
        case SDL_SCANCODE_B: return Key::B;
        case SDL_SCANCODE_C: return Key::C;
        case SDL_SCANCODE_D: return Key::D;
        case SDL_SCANCODE_E: return Key::E;
        case SDL_SCANCODE_F: return Key::F;
        case SDL_SCANCODE_G: return Key::G;
        case SDL_SCANCODE_H: return Key::H;
        case SDL_SCANCODE_I: return Key::I;
        case SDL_SCANCODE_J: return Key::J;
        case SDL_SCANCODE_K: return Key::K;
        case SDL_SCANCODE_L: return Key::L;
        case SDL_SCANCODE_M: return Key::M;
        case SDL_SCANCODE_N: return Key::N;
        case SDL_SCANCODE_O: return Key::O;
        case SDL_SCANCODE_P: return Key::P;
        case SDL_SCANCODE_Q: return Key::Q;
        case SDL_SCANCODE_R: return Key::R;
        case SDL_SCANCODE_S: return Key::S;
        case SDL_SCANCODE_T: return Key::T;
        case SDL_SCANCODE_U: return Key::U;
        case SDL_SCANCODE_V: return Key::V;
        case SDL_SCANCODE_W: return Key::W;
        case SDL_SCANCODE_X: return Key::X;
        case SDL_SCANCODE_Y: return Key::Y;
        case SDL_SCANCODE_Z: return Key::Z;

        // Numbers
        case SDL_SCANCODE_0: return Key::Num0;
        case SDL_SCANCODE_1: return Key::Num1;
        case SDL_SCANCODE_2: return Key::Num2;
        case SDL_SCANCODE_3: return Key::Num3;
        case SDL_SCANCODE_4: return Key::Num4;
        case SDL_SCANCODE_5: return Key::Num5;
        case SDL_SCANCODE_6: return Key::Num6;
        case SDL_SCANCODE_7: return Key::Num7;
        case SDL_SCANCODE_8: return Key::Num8;
        case SDL_SCANCODE_9: return Key::Num9;

        // Arrows
        case SDL_SCANCODE_UP:    return Key::Up;
        case SDL_SCANCODE_DOWN:  return Key::Down;
        case SDL_SCANCODE_LEFT:  return Key::Left;
        case SDL_SCANCODE_RIGHT: return Key::Right;

        // Functions
        case SDL_SCANCODE_F1: return Key::F1;
        case SDL_SCANCODE_F2: return Key::F2;
        case SDL_SCANCODE_F3: return Key::F3;
        case SDL_SCANCODE_F4: return Key::F4;
        case SDL_SCANCODE_F5: return Key::F5;
        case SDL_SCANCODE_F6: return Key::F6;
        case SDL_SCANCODE_F7: return Key::F7;
        case SDL_SCANCODE_F8: return Key::F8;
        case SDL_SCANCODE_F9: return Key::F9;
        case SDL_SCANCODE_F10: return Key::F10;
        case SDL_SCANCODE_F11: return Key::F11;
        case SDL_SCANCODE_F12: return Key::F12;

        // Special
        case SDL_SCANCODE_ESCAPE: return Key::Esc;
        case SDL_SCANCODE_SPACE:  return Key::Space;
        case SDL_SCANCODE_RETURN: return Key::Enter;
        case SDL_SCANCODE_LCTRL: return Key::LControl;
        case SDL_SCANCODE_RCTRL: return Key::RControl;

        default: return Key::Invalid;
    }
    }

    void tasy::init_input(void) {

        //Initialize SDL
        SDL_Init(SDL_INIT_EVENTS);

        //Create window
        win = SDL_CreateWindow("Input Test", 500, 500, SDL_WINDOW_RESIZABLE);
        
        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();
    }

    void tasy::update_input(void) {
        //Update previous frame with current one
        previous_frame = current_frame;
        mouseLastButtons = mouseButtons;
        mouseLastPos = mousePos;

        //Process input events
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_KEY_DOWN:
            {
                Key key = map_keyboard(event.key.scancode);
                if (key != Key::Invalid ) current_frame.set((uint16_t)key, true);
                    
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                Key key = map_keyboard(event.key.scancode);
                if (key != Key::Invalid ) current_frame.set((uint16_t)key, false);
                    
                break;
            }

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
                uint16_t button = map_mouse_button(event.button.button);
                if (button < 5) mouseButtons[button] = 1;
                    
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            {
                uint16_t button = map_mouse_button(event.button.button);
                if (button < 5) mouseButtons[button] = 0;
                    
                break;
            }

            case SDL_EVENT_QUIT:
            {
                SDL_DestroyWindow(win);
                SDL_Quit();
                exit(0);
            }

            default:
                break;
            }
        }

        //Update mouse position
        float x, y;
        SDL_GetMouseState(&x, &y);

        mousePos.x = (int) x;
        mousePos.y = (int) y;

    }

    bool tasy::get_key(Key key)
    {
        return current_frame[(uint16_t)key];
    }

    bool tasy::get_key_down(Key key)
    {
        return current_frame[(uint16_t)key]
            && !previous_frame[(uint16_t)key];
    }

    bool tasy::get_key_up(Key key)
    {
        return !current_frame[(uint16_t)key]
            && previous_frame[(uint16_t)key];
    }

    bool tasy::get_mouse(uint8_t button)
    {
        if (button >= 5) return false;

        return mouseButtons[button];
    }

    bool tasy::get_mouse_down(uint8_t button)
    {
        if (button >= 5) return false;

        return mouseButtons[button] && !mouseLastButtons[button];
    }

    bool tasy::get_mouse_up(uint8_t button)
    {
        if (button >= 5) return false;

        return !mouseButtons[button] && mouseLastButtons[button];
    }

    tasy::Vector2 tasy::get_mouse_position(void)
    {
        return mousePos;
    }

    tasy::Vector2 tasy::get_mouse_delta(void)
    {
        return {mousePos.x - mouseLastPos.x, mousePos.y - mouseLastPos.y};
    }

}