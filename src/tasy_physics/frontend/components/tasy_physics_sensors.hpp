#pragma once

#include <frontend/types/tasy_physics_geometries.hpp>
#include <hamilton/tasy_vec.hpp>


namespace tasy {

	struct sensor_fit_with_offset {
		float offset; // added to all dimensions for any shape
	};

	struct sensor_box {
		static constexpr geometry_type type = geometry_type::BOX;
		vec3_f32 half_extends;
		//vec3_f32 offset;
	};

	struct sensor_sphere {
		static constexpr geometry_type type = geometry_type::SPHERE;
		float radius;
		//vec3_f32 offset;
	};

	struct sensor_capsule {
		static constexpr geometry_type type = geometry_type::CAPSULE;
		float radius;
		float half_height;
		//vec3_f32 offset;
	};

	inline constexpr sensor_box make_sensor_box_default() {
		return sensor_box{
			.half_extends = vec3_f32::one * 0.5f
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr sensor_box make_sensor_box(vec3_f32 half_extends_, float offset_) {
		return sensor_box{
			.half_extends = half_extends_ + vec3_f32::one * offset_
			//,.offset = vec3_f32::zero
		};
	}

	inline constexpr sensor_sphere make_sensor_sphere_default() {
		return sensor_sphere{
			.radius = 0.5f
			//,.offset = vec3_f32::zero
		};
	}
	inline constexpr sensor_sphere make_sensor_sphere(float radius_, float offset_) {
		return sensor_sphere{
			.radius = radius_ + offset_
			//,.offset = vec3_f32::zero
		};
	}

	inline constexpr sensor_capsule make_sensor_capsule_default() {
		return sensor_capsule{
			.radius = 0.5f,
			.half_height = 0.5f
			//,.offset = vec3_f32::zero
		};
	}

	inline constexpr sensor_capsule make_sensor_capsule(float radius_, float half_height_, float offset_) {
		return sensor_capsule{
			.radius = radius_ + offset_,
			.half_height = half_height_ + offset_
			//,.offset = vec3_f32::zero
		};
	}

	inline constexpr sensor_fit_with_offset make_sensor_fit_with_offset(float offset_) {
		return sensor_fit_with_offset{
			.offset = offset_
		};
	}

}