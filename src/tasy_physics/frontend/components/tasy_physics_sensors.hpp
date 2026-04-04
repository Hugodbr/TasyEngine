#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>
#include <hamilton/tasy_vec.hpp>


namespace tasy {

	struct sensor_box {
		static constexpr geometry_type type = geometry_type::BOX;
		float half_x = 0.0f;
		float half_y = 0.0f;
		float half_z = 0.0f;
		vec2_f32 offset{};
	};

	struct sensor_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius = 0.0f;
		vec2_f32 offset{};
	};

	// Planes shouldn't be trigger
	//struct sensor_plane {
	//	static constexpr geometry_type type = geometry_type::PLANE;
	//	vec3_f32 normal = { 0.0f, 1.0f, 0.0f };
	//	float distance = 0.0f;
	//};

	struct sensor_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius = 0.0f;
		float half_height = 0.0f;
		vec2_f32 offset{};
	};

}