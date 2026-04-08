#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy {

	struct collider_box {
		static constexpr geometry_type type = geometry_type::BOX;
		float half_x;
		float half_y; 
		float half_z;
		vec3_f32 offset;
		bool is_trigger;
		float static_friction;
		float dynamic_friction;
		float restitution;
	};

	struct collider_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius;
		vec3_f32 offset;
		bool is_trigger;

		float static_friction;
		float dynamic_friction;
		float restitution;

	};

	struct collider_plane {
		static constexpr geometry_type type = geometry_type::PLANE;
		vec3_f32 normal;
		float distance;
		// can't be trigger

		float static_friction;
		float dynamic_friction;
		float restitution;
	};

    struct collider_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius;
		float half_height;
		vec3_f32 offset;
		bool is_trigger;

		// FIXME: @Hugodbr collider_capsule does not have the fields:
		//     - static_friction
		//     - dynamic_friction
		//     - restitution
		// FIXME: why is it repeated across all colliders? Maybe create another `struct collision_params { ... };` ? and inline it or add it as separate component
	};

	inline constexpr collider_box make_collider_box_default() {
		return collider_box{
			.half_x = 0.5f,
			.half_y = 0.5f,
			.half_z = 0.5f,
			.offset = vec3_f32{0.0f, 0.0f, 0.0f},
			.is_trigger = false,

			.static_friction = 0.5f,
			.dynamic_friction = 0.5f,
			.restitution = 0.6f,
		};
	}
	inline constexpr collider_sphere make_collider_sphere_default() {
		return collider_sphere{
			.radius = 0.5f,
			.offset = vec3_f32{0.0f, 0.0f, 0.0f},
			.is_trigger = false,

			.static_friction = 0.5f,
			.dynamic_friction = 0.5f,
			.restitution = 0.6f,
		};
	}
	inline constexpr collider_plane make_collider_plane_default() {
		return collider_plane{
			.normal = vec3_f32{0.0f, 1.0f, 0.0f},
			.distance = 0.0f,

			.static_friction = 0.5f,
			.dynamic_friction = 0.5f,
			.restitution = 0.6f,
		};
	}
	inline constexpr collider_capsule make_collider_capsule_default() {
		return collider_capsule{
			.radius = 0.5f,
			.half_height = 0.5f,
			.offset = vec3_f32{0.0f, 0.0f, 0.0f},
			.is_trigger = false,

			// .static_friction = 0.5f,
			// .dynamic_friction = 0.5f,
			// .restitution = 0.6f,
		};
	}
}