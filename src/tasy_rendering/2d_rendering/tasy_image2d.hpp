#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>

// (0,0) es la esquina superior izquierda, (1,1) la esquina inferior derecha

namespace tasy{
    struct image2d{
        vec2_f32 position; // Numero del 0 al 1
        vec2_f32 scale; // Numero del 0 al 1
        char name[32];
        unsigned int id;
    };
}

#endif