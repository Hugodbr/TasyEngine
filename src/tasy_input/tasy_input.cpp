#include "tasy_input.hpp"
#include <SDL3/SDL.h>
#include <tasy_error.hpp>
#include <sstream>

namespace tasy
{
    bool input::demands_close() {
		return input_requested_close;
    }

    // Mapping for mouse buttons to int
    uint8_t input::map_mouse_button(uint8_t mouseButton)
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
    input::Key input::map_keyboard(SDL_Scancode scancode) {
        return static_cast<Key>(scancode);
    }

    void input::init(HWND hwnd) {

        //Initialize SDL
        SDL_Init(SDL_INIT_EVENTS);

		//Creates window
        configure_external_window(hwnd);

        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();
    }

    void input::init()
    {
        //Initialize SDL
        SDL_Init(SDL_INIT_EVENTS);
        
        win = SDL_CreateWindow("Input Test", 500, 500, SDL_WINDOW_RESIZABLE);
    
        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();
    }

    void input::configure_external_window(HWND hwnd)
    {
        SDL_PropertiesID props = SDL_CreateProperties();

        // Tell SDL this is an existing external window handle:
        SDL_SetPointerProperty(props, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER, hwnd);

        // External src owns the window, SDL must not try to manage it:
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN, true);

        win = SDL_CreateWindowWithProperties(props);
        SDL_DestroyProperties(props);

        if (!win) {
            //SDL_Log("SDL_CreateWindowWithProperties failed: %s", SDL_GetError());
            tasy::debugbreak_fail_message("Window could not be initilized in SDL"+ std::string(SDL_GetError()));
        }
    }

    void input::update(void) {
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
                //SDL_DestroyWindow(win);
                //SDL_Quit();
                //exit(0);
                input_requested_close = true;
                break;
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

    void input::cleanup()
    {
        if (win) {
            SDL_DestroyWindow(win);
            win = nullptr;
        }
        SDL_Quit();

        // Reset keyboard states
        current_frame.reset();
        previous_frame.reset();

        // Reset mouse buttons
        mouseButtons.fill(0);
        mouseLastButtons.fill(0);

        // Reset mouse position
        mousePos = { 0, 0 };
        mouseLastPos = { 0, 0 };

        input_requested_close = false;
    }

    bool input::get_key(Key key)
    {
        return current_frame[(uint16_t)key];
    }

    bool input::get_key_down(Key key)
    {
        return current_frame[(uint16_t)key]
            && !previous_frame[(uint16_t)key];
    }

    bool input::get_key_up(Key key)
    {
        return !current_frame[(uint16_t)key]
            && previous_frame[(uint16_t)key];
    }

    bool input::get_mouse(mouse_button button)
    {
        return mouseButtons[(uint8_t)button];
    }

    bool input::get_mouse_down(mouse_button button)
    {
        return mouseButtons[(uint8_t)button] && !mouseLastButtons[(uint8_t)button];
    }

    bool input::get_mouse_up(mouse_button button)
    {
        return !mouseButtons[(uint8_t)button] && mouseLastButtons[(uint8_t)button];
    }

    input::screen_position input::get_mouse_position(void)
    {
        return mousePos;
    }

    input::screen_position input::get_mouse_delta(void)
    {
        return {mousePos.x - mouseLastPos.x, mousePos.y - mouseLastPos.y};
    }

    bool input::is_inside_rect(const rect& rect, int screen_w, int screen_h)
    {
        // Mouse en pixeles
        float mx = (float)mousePos.x;
        float my = (float)mousePos.y;

        // Rect en pixeles (convertido desde [0–1]) 
        float x = rect.position.x() * (float)screen_w;
        float y = rect.position.y() * (float)screen_h;
        float w = rect.scale.x() * (float)screen_w;
        float h = rect.scale.y() * (float)screen_h;

        if (rect.center) {
            x -= w * 0.5f;
            y -= h * 0.5f;
        }

        //Return if mouse position is inside the rect data
        return (mx >= x && mx <= x + w &&
            my >= y && my <= y + h);
    }

    /*
    void input::update_all_buttons(tasy::ecs& ecs, int screen_w, int screen_h)
    {
        
        auto buttons_view = ecs.iter_leading<tasy::button&, const tasy::rect&>(ecs::BUTTON_CMP_ID, ecs::RECT_CMP_ID);
        for (auto [entity_id, button, rect] : buttons_view) {
            update_button(button, rect, screen_w, screen_h);
        }
        
    }
    */

    void input::update_button(button& button, const rect& r, int screen_w, int screen_h)
    {
        //Checks if inside
        bool inside = is_inside_rect(r, screen_w, screen_h);

        //Reset click each frame
        button.clicked = false;

        //If inside
        if (inside)
        {
            //And pressed on this frame (first pressing frame)
            if (get_mouse_down(Mouse_L))
            {
                button.state = button::Pressed;
                button.clicked = true;
            }
            //If pressed (but not first frame)
            else if (get_mouse(Mouse_L))
            {
                button.state = button::Pressed;
            }
            //If over, but no pressed
            else
            {
                button.state = button::Hovered;
            }
        }
        //If not inside button
        else
        {
            button.state = button::Idle;
        }
    }

}