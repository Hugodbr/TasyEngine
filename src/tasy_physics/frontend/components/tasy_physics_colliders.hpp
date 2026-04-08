#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy {

	struct collider_box {
		static constexpr geometry_type type = geometry_type::BOX;
		vec3_f32 half_extends;
		vec3_f32 offset;

		float static_friction = 0.5f;
		float dynamic_friction = 0.5f;
		float restitution = 0.6f;

		// Need to test this damping first, because I'm not sure how it would work in practice:
		//float contact_damping;
	};

	struct collider_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius;
		vec3_f32 offset;

		float static_friction = 0.5f;
		float dynamic_friction = 0.5f;
		float restitution = 0.6f;

	};

	struct collider_plane {
		static constexpr geometry_type type = geometry_type::PLANE;
		vec3_f32 normal;
		float distance;
		// can't be trigger

		float static_friction = 0.5f;
		float dynamic_friction = 0.5f;
		float restitution = 0.6f;
	};

    struct collider_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius;
		float half_height;
		vec3_f32 offset;

		float static_friction = 0.5f;
		float dynamic_friction = 0.5f;
		float restitution = 0.6f;
	};

}