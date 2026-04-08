#pragma once

#include <limits>

#include <tasy_entity.hpp>

namespace tasy {

	struct rigidbody_static {

	};

	struct rigidbody_dynamic {

		float mass;
		float density;

		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;

		// TODO: pensar en que hacer con esto
		bool lock_linear_x = false;
		bool lock_linear_y = false;
		bool lock_linear_z = false;
		bool lock_angular_x = false;
		bool lock_angular_y = false;
		bool lock_angular_z = false;

		rigidbody_dynamic()
			: linear_damping_coef(1.0f), angular_damping_coef(1.0f)
			, max_linear_velocity(std::numeric_limits<float>::max()), max_angular_velocity(std::numeric_limits<float>::max())
			, mass(1.0f), density(1.0f)
		{
		};
	};

	struct rigidbody_kinematic {

		float linear_damping_coef;
		float angular_damping_coef;

		float max_linear_velocity;
		float max_angular_velocity;

		rigidbody_kinematic() 
			: linear_damping_coef(1.0f), angular_damping_coef(1.0f)
			, max_linear_velocity(std::numeric_limits<float>::max()), max_angular_velocity(std::numeric_limits<float>::max()) 
		{
		};
	};
}