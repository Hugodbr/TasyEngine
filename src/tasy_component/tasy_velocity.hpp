#ifndef TASY_VELOCITY
#define TASY_VELOCITY

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    struct velocity{
        vec3_f32 linear;
        vec3_f32 angular_body;
        vec3_f32 angular_world;
    };
}

#endif