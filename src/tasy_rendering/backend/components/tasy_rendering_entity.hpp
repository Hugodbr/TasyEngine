#include <cstdint>
namespace tasy {
	struct rendering_entity {
		const static uint8_t max_name_size = 32;
		char mesh_name[max_name_size];
	};
}