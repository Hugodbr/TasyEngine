#ifndef TASY_PHYSICS_TYPES
#define TASY_PHYSICS_TYPES

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>


namespace tasy {
	enum geometry {
		BOX,
		SPHERE,
		CAPSULE,
		PLANE
	};

	enum force_mode {
		FORCE,
		VELOCITY,
		ACCELERATION
	};

	struct add_force_cmd {
		entity_id entity;
		vec3<float> force;
		force_mode f_m;
	};

	struct add_collider_cmd {
		entity_id entity;
		geometry geo;
	};

	struct velocity_change_cmd {
		entity_id entity;
		vec3<float> vel;
	};
}

#endif // !TASY_PHYSICS_TYPES