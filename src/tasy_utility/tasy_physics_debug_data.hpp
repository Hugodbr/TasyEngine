#pragma once

#include <vector>
#include <hamilton/tasy_vec.hpp>
namespace tasy
{
    struct debug_data_line {
        vec3_f32 pos0;
        vec3_f32 pos1;
		uint32_t color;

        debug_data_line(
            vec3_f32 pos0,
            vec3_f32 pos1,
			uint32_t color)
            : pos0(pos0), pos1(pos1), color(color) { }
    };

	struct physics_debug_data {
        std::vector<debug_data_line> debug_data_lines_buffer {};
	};
}
