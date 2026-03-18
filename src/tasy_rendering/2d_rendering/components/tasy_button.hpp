#ifndef TASY_BUTTON
#define TASY_BUTTON

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    struct button{

        //States 
        enum ButtonState
        {
            Idle = 0,       //Out of button
            Hovered = 1,    //In button, but not pressed
            Pressed = 2     //In button, and pressed
        };

        char idle_texture[32];
        char hover_texture[32];
        char pressed_texture[32];
        
        //Current state
        ButtonState state = ButtonState::Idle; 

        //If it was clicked or not on this frame (First frame of state pressed = true)
        //This can be used to send events. If clicked we do... x (change a scene, for example)
        bool clicked = false;
    };
}

#endif