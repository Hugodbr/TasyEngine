#pragma once

#include <limits>

#include <tasy_entity.hpp>

namespace tasy {

	struct rigidbody_static 
	{ 
	};

	struct rigidbody_dynamic 
	{
		float mass;

		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;
	};

	struct rigidbody_kinematic 
	{
		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;
	};

	inline constexpr rigidbody_static make_rigidbody_static_default() {
		return rigidbody_static{
		};
	}

	inline constexpr rigidbody_dynamic make_rigidbody_dynamic_default() {
		return rigidbody_dynamic {
			.mass = 1.0f,
			.linear_damping_coef = 1.0f,
			.angular_damping_coef = 1.0f,
			.max_linear_velocity = (std::numeric_limits<float>::max)(),
			.max_angular_velocity = (std::numeric_limits<float>::max)(),
		};
	}

	inline constexpr rigidbody_kinematic make_rigidbody_kinematic_default() {
		return rigidbody_kinematic {
			.linear_damping_coef = 1.0f,
			.angular_damping_coef = 1.0f,
			.max_linear_velocity = (std::numeric_limits<float>::max)(),
			.max_angular_velocity = (std::numeric_limits<float>::max)(),
		};
	}
}