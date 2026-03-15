#ifndef TASY_BUTTON
#define TASY_BUTTON

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    struct button{
        char name[32];
        vec2_f32 position; // Numero del 0 al 1
        vec2_f32 scale; // Numero del 0 al 1
        int state = 0; // 0 - No pressed, 1 - Hovered, 2 - Pressed
    };
}

#endif