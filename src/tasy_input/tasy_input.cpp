#include "tasy_input.hpp"
#include <SDL3/SDL.h>
#include <tasy_error.hpp>
#include <sstream>

// FIXME: Windows only!
#include <windows.h>

namespace tasy
{
    bool input::demands_close() const {
		return input_requested_close;
    }

    // Mapping for mouse buttons to int
    uint8_t input::map_mouse_button(uint8_t mouseButton) const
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
    input::Key input::map_keyboard(SDL_Scancode scancode) const {
		if (((int)scancode) >= ((int)KEYEND)) return Key::INVALID;
        return static_cast<Key>(scancode);
    }

    bool input::init(HWND hwnd) {

        //Initialize SDL
        if (!SDL_Init(SDL_INIT_EVENTS)) {
            std::cerr << "[tasy_input] Ha fallado la inicializacion de SDL_Init\n";
            return false;
        }

		//Creates window
        configure_external_window(hwnd);

        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();
        return true;
    }

    bool input::init()
    {
        //Initialize SDL
        if (!SDL_Init(SDL_INIT_EVENTS))
            return false;
        window.reset(SDL_CreateWindow("Input Test", 500, 500, SDL_WINDOW_RESIZABLE));
    
        //Reset and empty inputs
        current_frame.reset();
        previous_frame.reset();

        return true;
    }

    void input::configure_external_window(HWND hwnd)
    {
        SDL_PropertiesID props = SDL_CreateProperties();

        // Tell SDL this is an existing external window handle:
        SDL_SetPointerProperty(props, SDL_PROP_WINDOW_CREATE_WIN32_HWND_POINTER, hwnd);

        // External src owns the window, SDL must not try to manage it:
        SDL_SetBooleanProperty(props, SDL_PROP_WINDOW_CREATE_EXTERNAL_GRAPHICS_CONTEXT_BOOLEAN, true);

        window.reset(SDL_CreateWindowWithProperties(props));
        SDL_DestroyProperties(props);

        if (!window) {
            //SDL_Log("SDL_CreateWindowWithProperties failed: %s", SDL_GetError());
            tasy::debugbreak_fail_message("Window could not be initilized in SDL"+ std::string(SDL_GetError()));
        }
    }

    void input::update(void) {
        //Update previous frame with current one
        previous_frame = current_frame;
        mouse_last_buttons = mouse_buttons;
        mouse_last_pos = mouse_pos;

        //Process input events
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_KEY_DOWN:
            {
                Key key = map_keyboard(event.key.scancode);
                if (key != Key::INVALID ) current_frame.set((uint16_t)key, true);
                    
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                Key key = map_keyboard(event.key.scancode);
                if (key != Key::INVALID ) current_frame.set((uint16_t)key, false);
                    
                break;
            }

            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
                uint16_t button = map_mouse_button(event.button.button);
                if (button < 5) mouse_buttons.set(button);
                    
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            {
                uint16_t button = map_mouse_button(event.button.button);
                if (button < 5) mouse_buttons.reset(button);
                    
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

        mouse_pos.x() = static_cast<screen_position::scalar_type>(x);
        mouse_pos.y() = static_cast<screen_position::scalar_type>(y);

    }

    void input::cleanup()
    {
        window.reset();
        SDL_Quit();

        // Reset keyboard states
        current_frame.reset();
        previous_frame.reset();

        // Reset mouse buttons
        mouse_buttons.reset();
        mouse_last_buttons.reset();

        // Reset mouse position
        mouse_pos = { 0, 0 };
        mouse_last_pos = { 0, 0 };

        input_requested_close = false;
    }

    bool input::get_key(Key key) const
    {
        return current_frame.test(static_cast<uint8_t>(key));
    }

    bool input::get_key_down(Key key) const
    {
        return current_frame.test(static_cast<uint8_t>(key))
            && !previous_frame.test(static_cast<uint8_t>(key));
    }

    bool input::get_key_up(Key key) const
    {
        return !current_frame.test(static_cast<uint8_t>(key))
            && previous_frame.test(static_cast<uint8_t>(key));
    }

    bool input::get_mouse(mouse_button button) const
    {
        return mouse_buttons.test(static_cast<uint8_t>(button));
    }

    bool input::get_mouse_down(mouse_button button) const
    {
        return mouse_buttons.test(static_cast<uint8_t>(button)) && !mouse_last_buttons.test(static_cast<uint8_t>(button));
    }

    bool input::get_mouse_up(mouse_button button) const
    {
        return !mouse_buttons.test(static_cast<uint8_t>(button)) && mouse_last_buttons.test(static_cast<uint8_t>(button));
    }

    input::screen_position input::get_mouse_position(void) const
    {
        return mouse_pos;
    }

    input::screen_position input::get_mouse_delta(void) const
    {
        return {mouse_pos.x() - mouse_last_pos.x(), mouse_pos.y() - mouse_last_pos.y()};
    }

    void input::set_mouse_position(input::screen_position pos)
    {
        SDL_WarpMouseInWindow(window.get(), static_cast<float>(pos.x()), static_cast<float>(pos.y()));
        mouse_pos = pos;
    }

    void input::toggle_show_cursor(bool show)
    {
        ShowCursor(show);
    }

    static inline constexpr bool is_inside_rect(const tasy::vec4_f32 xywh, const tasy::vec2_f32 mouse_position) {
        return
            (mouse_position.x() >= xywh.x()
            && mouse_position.x() <= xywh.x() + xywh.z()
            && mouse_position.y() >= xywh.y()
            && mouse_position.y() <= xywh.y() + xywh.w()
        );
    }
    static inline constexpr vec4_f32 rect_to_pixel_xywh(const tasy::rect r, const tasy::vec2_f32 screen_size) {
        // Rect en pixeles (convertido desde [0–1]) 
        float x = r.position.x() * screen_size.x();
        float y = r.position.y() * screen_size.y();
        float w = r.scale.x() * screen_size.x();
        float h = r.scale.y() * screen_size.y();
        return {x, y, w, h};
    }

    bool input::is_inside_rect_corner(const rect_corner rectangle, const screen_position point, const screen_position screen_size) const
    {
        // Mouse en pixeles
        float mx = static_cast<float>(point.x());
        float my = static_cast<float>(point.y());

        const vec4_f32 xywh = rect_to_pixel_xywh(rectangle, vec2_f32{
            static_cast<float>(screen_size.x()),
            static_cast<float>(screen_size.y())
        });
        return is_inside_rect(xywh, {mx, my});
    }
    bool input::is_inside_rect_centered(const rect_centered rectangle, const screen_position point, const screen_position screen_size) const
    {
        // Mouse en pixeles
        float mx = static_cast<float>(point.x());
        float my = static_cast<float>(point.y());

        // Rect en pixeles (convertido desde [0–1]) 
        vec4_f32 xywh = rect_to_pixel_xywh(rectangle, vec2_f32{
            static_cast<float>(screen_size.x()),
            static_cast<float>(screen_size.y())
        });

        xywh.x() -= xywh.z() * 0.5f;
        xywh.y() -= xywh.w() * 0.5f;
        return is_inside_rect(xywh, {mx, my});
    }

    /*
    void input::update_all_buttons(tasy::ecs& ecs, int screen_w, int screen_h)
    {
        
        auto buttons_view = ecs.iter_leading<tasy::button&, const tasy::rect&>();
        for (auto [entity_id, button, rect] : buttons_view) {
            update_button(button, rect, screen_w, screen_h);
        }
        
    }
    */

    static void update_button_inside(const input &in, button &b) {
        b.state = button::Hovered;
        if (in.get_mouse(input::MOUSE_L))
            b.state |= button::Pressed;
        if (in.get_mouse_down(input::MOUSE_L))
            b.state |= button::Clicked;

    }
    static inline void update_button_outside(button &b) {
        b.state = button::Idle;
    }

    void input::update_button_centered(button& button, const rect_centered r, int screen_w, int screen_h) const
    {
        //Checks if inside
        const bool inside = is_inside_rect_centered(r, get_mouse_position(), screen_position{
            static_cast<screen_position::scalar_type>(screen_w),
            static_cast<screen_position::scalar_type>(screen_h)
        });

        //Reset click each frame
        button.state = button::None;
        // button.state = button::Idle;

        //If inside
        if (inside)
        {
            update_button_inside(*this, button);
        }
        //If not inside button
        else
        {
            update_button_outside(button);
        }
    }
    void input::update_button_corner(button& button, const rect_corner r, int screen_w, int screen_h) const
    {
        //Checks if inside
        const bool inside = is_inside_rect_corner(r, get_mouse_position(), screen_position{
            static_cast<screen_position::scalar_type>(screen_w),
            static_cast<screen_position::scalar_type>(screen_h)
        });

        //Reset click each frame
        button.state = button::None;
        // button.state = button::Idle;

        //If inside
        if (inside)
        {
            update_button_inside(*this, button);
        }
        //If not inside button
        else
        {
            update_button_outside(button);
        }
    }
}