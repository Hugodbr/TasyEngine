#pragma once

#include <vector>

namespace tasy
{
    struct debug_data {
        // ignorad de momento
    };

	struct physics_debug_data {
        std::vector<debug_data> debug_data_buffer {};
	};
}
