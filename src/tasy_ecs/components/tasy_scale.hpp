#ifndef TASY_SCALE
#define TASY_SCALE

#include "hamilton/tasy_vec.hpp"

namespace tasy{
    // TODO: maybe `using scale = vec3_f32;`
    struct [[deprecated("Move to tasy_physics or tasy_component")]] scale{
        vec3_f32 scale;
    };
}

#endif