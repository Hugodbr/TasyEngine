#ifndef TASY_VELOCITY
#define TASY_VELOCITY

#include <hamilton/tasy_vec.hpp>

namespace tasy
{
    struct velocity {
        // read-write for dynamic and kinematic
        vec3_f32 linear;

        // read-write only for kinematic bodies
        vec3_f32 angular_body;

        // read-write for dynamic and kinematic
        vec3_f32 angular_world;
    };

    inline constexpr velocity make_velocity_default() {
        return velocity{
            .linear = vec3_f32::zero,
            .angular_body = vec3_f32::zero,
            .angular_world = vec3_f32::zero
        };
    }
}

#endif