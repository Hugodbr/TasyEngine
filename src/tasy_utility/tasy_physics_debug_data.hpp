#pragma once

#include <vector>
#include <hamilton/tasy_vec.hpp>

namespace tasy
{

	enum debug_material {
		MTRL_RED,
		MTRL_GREEN,
		MTRL_BLUE,
		MTRL_WHITE,
		MTRL_YELLOW,
		MTRL_COUNT
	};

	const std::string debug_material_keys[MTRL_COUNT]{
		"tasy/debug_red",
		"tasy/debug_green",
		"tasy/debug_blue",
		"tasy/debug_white",
		"tasy/debug_yellow"
	};
	
    struct debug_data_line {
        vec3_f32 pos0;
        vec3_f32 pos1;
        debug_material mtrl;

        debug_data_line(
            vec3_f32 pos0,
            vec3_f32 pos1,
            debug_material mtrl)
            : pos0(pos0), pos1(pos1), mtrl(mtrl) { }
    };

	struct physics_debug_data {
        std::vector<debug_data_line> debug_data_lines_buffer {};
	};
}
