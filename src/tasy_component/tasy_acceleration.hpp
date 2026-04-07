#pragma once

#include <hamilton/tasy_vec.hpp>

namespace tasy
{
    struct acceleration {
        vec3_f32 linear;
        vec3_f32 angular_body;
        vec3_f32 angular_world;
    };
}
