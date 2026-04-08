#pragma once
#include <cstdint>
#include "../tasy_rendering_types.hpp"
#include <tasy_inplace_string.hpp>
#include <hamilton/tasy_vec.hpp>
namespace tasy {
	using rendering_entity_id_t = rendering_scene_object_identifier;
	struct rendering_entity {
		static constexpr size_t max_name_size = 32;
		inplace_string<max_name_size> mesh_name;
		const rendering_entity_id_t rendering_entity_id;
		//This is internal data
		//const tasy::vec3_f32 convert_to_normalized_cube_size_multiplier{ 1.0f, 1.0f, 1.0f };
	};
}