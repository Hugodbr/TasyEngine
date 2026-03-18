#pragma once

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>
#include <frontend/types/tasy_physics_force_modes.hpp>


namespace tasy 
{
	/**
	Adds a force to a PhysX entity.
	*/
	struct add_force_cmd {
		entity_id entity;
		vec3<float> force;
		force_mode f_m;
	};
}