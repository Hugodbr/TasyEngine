
#pragma once

#include "../tasy_rendering_types.hpp"
#include <tasy_inplace_string.hpp>

namespace tasy {
	using world_image_id_t = rendering_scene_object_identifier;
	struct world_image {
		static constexpr size_t max_name_size = 32;
		inplace_string<max_name_size> image_name;
		world_image_id_t world_image_id;
		//This is internal data
		//tasy::vec3_f32 convert_to_normalized_cube_size_multiplier;
	};
    inline constexpr world_image make_world_image_default() {
		return world_image{
			.image_name = inplace_string<world_image::max_name_size>{},
			.world_image_id = world_image_id_t{.value = 0}
			// .convert_to_normalized_cube_size_multiplier = tasy::vec3_f32{ 1.0f, 1.0f, 1.0f }
		};
	};
}