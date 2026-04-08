#pragma once
#include <cstdint>
#include "../tasy_rendering_types.hpp"
#include <tasy_inplace_string.hpp>
namespace tasy {
	using rendering_entity_id_t = rendering_scene_object_identifier;
	struct rendering_entity {
		static constexpr size_t max_name_size = 32;
		inplace_string<max_name_size> mesh_name;
		rendering_entity_id_t rendering_entity_id;
	};
}