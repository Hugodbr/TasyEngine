#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>
#include <hamilton/tasy_vec.hpp>


namespace tasy {

	struct sensor_box {
		static constexpr geometry_type type = geometry_type::BOX;
		float half_x;
		float half_y;
		float half_z;
		vec2_f32 offset;
	};

	struct sensor_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius;
		vec2_f32 offset;
	};

	// Planes shouldn't be trigger
	//struct sensor_plane {
	//	static constexpr geometry_type type = geometry_type::PLANE;
	//	vec3_f32 normal = { 0.0f, 1.0f, 0.0f };
	//	float distance = 0.0f;
	//};

	struct sensor_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius;
		float half_height;
		vec2_f32 offset;
	};

	inline constexpr sensor_box make_sensor_box_default() {
		return sensor_box{
			.half_x = 0.5f,
			.half_y = 0.5f,
			.half_z = 0.5f,
			.offset = {0.0f, 0.0f}
		};
	}

	inline constexpr sensor_sphere make_sensor_sphere_default() {
		return sensor_sphere{
			.radius = 0.5f,
			.offset = {0.0f, 0.0f}
		};
	}

	inline constexpr sensor_capsule make_sensor_capsule_default() {
		return sensor_capsule{
			.radius = 0.5f,
			.half_height = 0.5f,
			.offset = {0.0f, 0.0f}
		};
	}

	// inline constexpr sensor_plane make_sensor_plane_default() {
	// 	return sensor_plane{
	// 		.normal = { 0.0f, 1.0f, 0.0f },
	// 		.distance = 0.0f
	// 	};
	// }
}