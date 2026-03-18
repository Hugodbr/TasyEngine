#ifndef TASY_PHYSICS_TYPES
#define TASY_PHYSICS_TYPES

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>


namespace tasy {
	/**
	Defines the geometry used in an add_collider_cmd command.
	*/
	enum geometry {
		BOX,
		SPHERE,
		CAPSULE,
		PLANE
	};

	/**
	Defines the force mode used in an add_force_cmd command.
	*/
	enum force_mode {
		FORCE,
		VELOCITY,
		ACCELERATION
	};

	enum msg_type {
		ADD_COLLIDER_CMD,
		ADD_FORCE_CMD,
		VELOCITY_CHANGE_CMD
	};

	/**
	Adds a collider to an entity.
	*/
	struct add_collider_cmd {
		entity_id entity;
		geometry geo;
	};

	/**
	Adds a force to a PhysX entity.
	*/
	struct add_force_cmd {
		entity_id entity;
		vec3<float> force;
		force_mode f_m;
	};

	/**
	Changes the velocity of a PhysX entity
	*/
	struct velocity_change_cmd {
		entity_id entity;
		vec3<float> vel;
	};

	//// Generic command type for space minimization. Contains one of the three message types.
	//union generic_physics_cmd {
	//	add_collider_cmd a_c_cmd;
	//	add_force_cmd a_f_cmd;
	//	velocity_change_cmd v_c_cmd;

	//	generic_physics_cmd(add_collider_cmd cmd) { a_c_cmd = cmd; };
	//	generic_physics_cmd(add_force_cmd cmd) { a_f_cmd = cmd; };
	//	generic_physics_cmd(velocity_change_cmd cmd) { v_c_cmd = cmd; };

	//	generic_physics_cmd() { a_c_cmd = add_collider_cmd(); a_f_cmd = add_force_cmd(); v_c_cmd = velocity_change_cmd(); };

	//	void operator=(generic_physics_cmd& other) { a_c_cmd = other.a_c_cmd; a_f_cmd = other.a_f_cmd; v_c_cmd = other.v_c_cmd; }
	//	generic_physics_cmd(generic_physics_cmd& other){ a_c_cmd = other.a_c_cmd; a_f_cmd = other.a_f_cmd; v_c_cmd = other.v_c_cmd; }
	//};

	//// Contains a generic command, as well as an identifier for the type of command it is.
	//struct physics_cmd {
	//	msg_type type;
	//	generic_physics_cmd cmd{};

	//	
	//	physics_cmd(add_collider_cmd new_cmd) : cmd(new_cmd) { type = ADD_COLLIDER_CMD; };
	//	physics_cmd(add_force_cmd new_cmd) : cmd(new_cmd) { type = ADD_FORCE_CMD; };
	//	physics_cmd(velocity_change_cmd new_cmd) : cmd(new_cmd) {type = VELOCITY_CHANGE_CMD; };

	//	physics_cmd() : cmd() {};
	//};
}

#endif // !TASY_PHYSICS_TYPES