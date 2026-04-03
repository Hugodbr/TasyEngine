#pragma once

#include <limits>

#include <tasy_entity.hpp>

namespace tasy {

	struct rigidbody_static {
        // rb static data

	};

	struct rigidbody_dynamic {
        // rb dynamic data

		float mass = 1.0f;
		float density = 1.0f;

		float linear_damping_coef = 0;
		float angular_damping_coef = 0;

		float max_linear_velocity = std::numeric_limits<float>::max();
		float max_angular_velocity = std::numeric_limits<float>::max();

		bool lock_linear_x = false;
		bool lock_linear_y = false;
		bool lock_linear_z = false;
		bool lock_angular_x = false;
		bool lock_angular_y = false;
		bool lock_angular_z = false;
	};

	struct rigidbody_kinematic {
        // rb kinematic data

		float linear_damping_coef = 0;
		float angular_damping_coef = 0;

		float max_linear_velocity = std::numeric_limits<float>::max();
		float max_angular_velocity = std::numeric_limits<float>::max();

	};
}