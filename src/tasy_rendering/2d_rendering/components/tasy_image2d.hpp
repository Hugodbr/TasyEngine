#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    struct image2d{
        char name[32];
        vec2_f32 position; // Numero del 0 al 1
        vec2_f32 scale; // Numero del 0 al 1
        bool center = false; // False: La posicion desde la esquina superior izquierda; True: La posicion desde el centro de la imagen
        unsigned int id = 0;
    };
}

#endif