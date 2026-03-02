#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include "hamilton/tasy_vec.hpp"

namespace tasy{
    struct image2d{
        vec2_f32 position;
        vec2_f32 scale;
        unsigned int id;
    };
}

#endif