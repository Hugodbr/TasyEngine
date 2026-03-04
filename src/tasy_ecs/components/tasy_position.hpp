#ifndef TASY_POSITION
#define TASY_POSITION

#include "hamilton/tasy_vec.hpp"

namespace tasy{
    // TODO: maybe `using position = vec3_f32;`
    struct [[deprecated("Move to tasy_physics, tasy_component or tasy_rendering")]] position{
        vec3_f32 pos;
    };
}

#endif