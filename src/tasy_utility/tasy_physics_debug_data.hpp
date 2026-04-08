#pragma once

#include <vector>
#include <hamilton/tasy_vec.hpp>

namespace tasy
{
    struct debug_data_line {
        vec3_f32 pos0;
        vec3_f32 color0;
        vec3_f32 pos1;
        vec3_f32 color1;

        debug_data_line(
            vec3_f32 pos0,
            vec3_f32 color0,
            vec3_f32 pos1,
            vec3_f32 color1)
            : pos0(pos0), color0(color0), pos1(pos1), color1(color1) { }
    };

	struct physics_debug_data {
        std::vector<debug_data_line> debug_data_lines_buffer {};
	};
}
