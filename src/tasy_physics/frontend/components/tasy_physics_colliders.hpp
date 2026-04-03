#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy {

	struct collider_box {
		static constexpr geometry_type type = geometry_type::BOX;
		float half_x = 0.0f;
		float half_y = 0.0f; 
		float half_z = 0.0f;
		vec3_f32 offset{};
		bool is_trigger = false;
	};

	struct collider_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius = 0.0f;
		vec3_f32 offset{};
		bool is_trigger = false;

	};

	struct collider_plane {
		static constexpr geometry_type type = geometry_type::PLANE;
		vec3_f32 normal = {0.0f, 1.0f, 0.0f};
		float distance = 0.0f;
		// can't be trigger
	};

    struct collider_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius = 0.0f;
		float half_height = 0.0f;
		vec3_f32 offset{};
		bool is_trigger = false;
	};

}