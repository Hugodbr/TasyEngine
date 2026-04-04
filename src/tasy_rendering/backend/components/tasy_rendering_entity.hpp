#include <cstdint>
#include <tasy_inplace_string.hpp>
namespace tasy {
	struct rendering_entity {
		const static uint8_t max_name_size = 32;
		inplace_string<max_name_size> mesh_name;
	};
}