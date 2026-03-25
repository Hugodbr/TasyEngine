#ifndef TASY_BUTTON
#define TASY_BUTTON

namespace tasy{
    struct button{
        const static size_t texture_name_size = 32; 

        //States 
        enum ButtonState
        {
            Idle = 0,       //Out of button
            Hovered = 1,    //In button, but not pressed
            Pressed = 2     //In button, and pressed
        };

        char idle_texture[texture_name_size];
        char hover_texture[texture_name_size];
        char pressed_texture[texture_name_size];
        
        //Current state
        ButtonState state = ButtonState::Idle; 

        //If it was clicked or not on this frame (First frame of state pressed = true)
        //This can be used to send events. If clicked we do... x (change a scene, for example)
        bool clicked = false;
    };
}

#endif