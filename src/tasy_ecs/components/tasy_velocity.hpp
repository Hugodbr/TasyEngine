#ifndef TASY_VELOCITY
#define TASY_VELOCITY

#include "hamilton/tasy_vec.hpp"

namespace tasy{
    struct [[deprecated("Move to tasy_physics or tasy_component")]] velocity{
        vec3_f32 linear;
        vec3_f32 angular;
    };
}

#endif