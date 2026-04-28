#pragma once
#include <cstdint>
#include "../tasy_rendering_types.hpp"
#include <tasy_inplace_string.hpp>
#include <hamilton/tasy_vec.hpp>
namespace tasy {
	using rendering_entity_id_t = rendering_scene_object_identifier;
	static inline constexpr size_t rendering_entity_max_name_size = 31;
	struct rendering_entity {
		inplace_string<rendering_entity_max_name_size> mesh_name;
		rendering_entity_id_t rendering_entity_id;
		//This is internal data
		//tasy::vec3_f32 convert_to_normalized_cube_size_multiplier;
	};

	struct rendering_entity_descriptor {
		inplace_string<rendering_entity_max_name_size> mesh_name;
	};
	inline constexpr rendering_entity_descriptor make_rendering_entity_descriptor(const std::string_view mesh_name) {
		return rendering_entity_descriptor{
			.mesh_name = inplace_string<rendering_entity_max_name_size>{mesh_name}
		};
	};

	inline constexpr rendering_entity make_rendering_entity_default() {
		return rendering_entity{
			.mesh_name = inplace_string<rendering_entity_max_name_size>{},
			.rendering_entity_id = rendering_entity_id_t{.value = 0}
			// .convert_to_normalized_cube_size_multiplier = tasy::vec3_f32{ 1.0f, 1.0f, 1.0f }
		};
	};
}