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
	};

	struct rigidbody_kinematic {
        // rb kinematic data
		entity entity;
		tasy::vec3<float> position;
		tasy::vec3<float> rotation;
	};
}