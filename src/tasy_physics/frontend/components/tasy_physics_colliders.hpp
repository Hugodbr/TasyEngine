#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy {

	struct collider_autofit {};
	
	struct collider_box {
		static constexpr geometry_type type = geometry_type::BOX;
		vec3_f32 half_extends;
		//vec3_f32 offset;
	};

	struct collider_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius;
		//vec3_f32 offset;
	};

    struct collider_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius;
		float half_height;
		//vec3_f32 offset;
	};

	struct physics_material {
		float static_friction;
		float dynamic_friction;
		float restitution;
	};

	inline constexpr collider_box make_collider_box_default() {
		return collider_box{
			.half_extends = vec3_f32::one * 0.5f
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr collider_box make_collider_box(vec3_f32 size) {
		return collider_box{
			.half_extends = size
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr collider_sphere make_collider_sphere_default() {
		return collider_sphere{
			.radius = 0.5f
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr collider_sphere make_collider_sphere(float radius_) {
		return collider_sphere{
			.radius = radius_
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr collider_capsule make_collider_capsule_default() {
		return collider_capsule{
			.radius = 0.5f,
			.half_height = 0.5f
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr collider_capsule make_collider_capsule(float radius_, float half_height_) {
		return collider_capsule{
			.radius = radius_,
			.half_height = half_height_
			//,.offset = vec3_f32::zero
		};
	}

	inline constexpr physics_material make_material_default() {
		return physics_material{
			.static_friction = 0.5f,
			.dynamic_friction = 0.5f,
			.restitution = 0.6f
		};
	}
	inline constexpr physics_material make_material(float static_friction_, float dynamic_friction_, float restitution_) {
		return physics_material{
			.static_friction = static_friction_,
			.dynamic_friction = dynamic_friction_,
			.restitution = restitution_
		};
	}
}