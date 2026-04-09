#pragma once

#include <hamilton/tasy_vec.hpp>

namespace tasy
{
    struct acceleration {
        // read-write for dynamic and kinematic
        vec3_f32 linear;

        // read-write only for kinematic bodies
        vec3_f32 angular_body;

        // read-write for dynamic and kinematic
        vec3_f32 angular_world;
    };

    inline constexpr acceleration make_acceleration_default() {
        return acceleration{
            .linear = vec3_f32::zero,
            .angular_body = vec3_f32::zero,
            .angular_world = vec3_f32::zero
        };
    }
}
