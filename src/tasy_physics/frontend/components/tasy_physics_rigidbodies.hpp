#pragma once

#include <limits>

#include <tasy_entity.hpp>

namespace tasy {

	struct rigidbody_static {
        // rb static data

	};

	struct rigidbody_dynamic {
        // rb dynamic data

		float mass;
		float density;

		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;

		bool lock_linear_x;
		bool lock_linear_y;
		bool lock_linear_z;
		bool lock_angular_x;
		bool lock_angular_y;
		bool lock_angular_z;
	};

	struct rigidbody_kinematic {
        // rb kinematic data

		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;
	};

	// NOTE: to add components to the ecs they must be all conjunctively:
	//    - trivially default constructible
	//    - trivially copyable
	//    - trivially destructible
	// Whcih means they cannot have default-member-initializers, so we provide these functions to create default values for these components
	inline constexpr rigidbody_dynamic make_rigidbody_dynamic_default() {
		return rigidbody_dynamic {
			.mass = 1.0f,
			.density = 1.0f,

			.linear_damping_coef = 0,
			.angular_damping_coef = 0,

			.max_linear_velocity = (std::numeric_limits<float>::max)(),
			.max_angular_velocity = (std::numeric_limits<float>::max)(),

			.lock_linear_x = false,
			.lock_linear_y = false,
			.lock_linear_z = false,
			.lock_angular_x = false,
			.lock_angular_y = false,
			.lock_angular_z = false,
		};
	}

	inline constexpr rigidbody_kinematic make_rigidbody_kinematic_default() {
		return rigidbody_kinematic {
			.linear_damping_coef = 0,
			.angular_damping_coef = 0,
			.max_linear_velocity = (std::numeric_limits<float>::max)(),
			.max_angular_velocity = (std::numeric_limits<float>::max)(),
		};
	}
}