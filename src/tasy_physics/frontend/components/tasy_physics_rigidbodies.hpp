#pragma once

#include <tasy_entity.hpp>

namespace tasy {

	struct rigidbody_static {
        // rb static data
		entity entity;
	};

	struct rigidbody_dynamic {
        // rb dynamic data
		entity entity;
		float mass;

		bool lock_linear_x = false;
		bool lock_linear_y = false;
		bool lock_linear_z = false;
		bool lock_angular_x = false;
		bool lock_angular_y = false;
		bool lock_angular_z = false;
	};

	struct rigidbody_kinematic {
        // rb kinematic data
		entity entity;
		tasy::vec3<float> position;
		tasy::vec3<float> rotation;

	};
}