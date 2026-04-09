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
		rendering_entity_id_t rendering_entity_id;
		//This is internal data
		//tasy::vec3_f32 convert_to_normalized_cube_size_multiplier;
	};

	inline constexpr rendering_entity make_rendering_entity_default() {
		return rendering_entity{
			.mesh_name = inplace_string<rendering_entity::max_name_size>{},
			.rendering_entity_id = rendering_entity_id_t{.value = 0}
			// .convert_to_normalized_cube_size_multiplier = tasy::vec3_f32{ 1.0f, 1.0f, 1.0f }
		};
	};
}