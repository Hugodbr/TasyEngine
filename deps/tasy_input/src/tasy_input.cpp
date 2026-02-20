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

    static Vector2 mousePos = {0,0};
    static Vector2 mouseLastPos = {0,0};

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
    static Key map_keyboard(SDL_Scancode scancode) {
        return static_cast<Key>(scancode);
    }

    void init_input(void) {

        //Initialize SDL
        SDL_Init(SDL_INIT_EVENTS);

        //Create window
        win = SDL_CreateWindow("Input Test", 500, 500, SDL_WINDOW_RESIZABLE);
        
        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();
    }

    void update_input(void) {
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

    bool get_key(Key key)
    {
        return current_frame[(uint16_t)key];
    }

    bool get_key_down(Key key)
    {
        return current_frame[(uint16_t)key]
            && !previous_frame[(uint16_t)key];
    }

    bool get_key_up(Key key)
    {
        return !current_frame[(uint16_t)key]
            && previous_frame[(uint16_t)key];
    }

    bool get_mouse(uint8_t button)
    {
        if (button >= 5) return false;

        return mouseButtons[button];
    }

    bool get_mouse_down(uint8_t button)
    {
        if (button >= 5) return false;

        return mouseButtons[button] && !mouseLastButtons[button];
    }

    bool get_mouse_up(uint8_t button)
    {
        if (button >= 5) return false;

        return !mouseButtons[button] && mouseLastButtons[button];
    }

    Vector2 get_mouse_position(void)
    {
        return mousePos;
    }

    Vector2 get_mouse_delta(void)
    {
        return {mousePos.x - mouseLastPos.x, mousePos.y - mouseLastPos.y};
    }

}