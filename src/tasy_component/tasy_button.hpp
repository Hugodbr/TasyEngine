#ifndef TASY_BUTTON_HPP
#define TASY_BUTTON_HPP

#include <cstdint>
#include <type_traits>
#include <tasy_inplace_string.hpp>

namespace tasy {
    struct button {
        static inline constexpr size_t texture_name_size = 31; 

        // Current State 
        enum ButtonState : std::uint8_t
        {
            None = 0,       //Out of button
            Idle = None,    //In button, but not hovered or pressed
            
            Hovered = 1 << 0,    //In button, but not pressed
            Pressed = 1 << 1,     //In button, and pressed

            //If it was clicked or not on this frame (First frame of state pressed = true)
            //This can be used to send events. If clicked we do... x (change a scene, for example)
            Clicked = 1 << 2     //In button, and first frame of pressed (can be used to trigger events)
        };
        
        std::underlying_type_t<ButtonState> state;
        // static_assert(false);
        // char idle_texture[texture_name_size];
        // char hover_texture[texture_name_size];
        // char pressed_texture[texture_name_size];

        // FIXME: REMOVE
        tasy::inplace_string<texture_name_size> idle_texture;
        tasy::inplace_string<texture_name_size> hover_texture;
        tasy::inplace_string<texture_name_size> pressed_texture;
    };
    inline bool is_button_pressed(const button& b) {
        return (b.state & button::Pressed) != 0;
	}
    inline bool is_button_hovered(const button& b) {
        return (b.state & button::Hovered) != 0;
    }
    inline bool is_button_clicked(const button& b) {
        return (b.state & button::Clicked) != 0;
	}
    inline bool is_button_idle(const button& b) {
        return b.state == button::Idle;
	}

    inline button make_button(button::ButtonState state, const std::string_view idle_texture, const std::string_view hover_texture, const std::string_view pressed_texture) {
        return button{
            .state = static_cast<std::underlying_type_t<button::ButtonState>>(state),
            .idle_texture = tasy::inplace_string<button::texture_name_size>{idle_texture},
            .hover_texture = tasy::inplace_string<button::texture_name_size>{hover_texture},
            .pressed_texture = tasy::inplace_string<button::texture_name_size>{pressed_texture}
        };
    }
    inline button make_button_idle(const std::string_view idle_texture, const std::string_view hover_texture, const std::string_view pressed_texture) {
        return make_button(button::Idle, idle_texture, hover_texture, pressed_texture);
    }
}

#endif
