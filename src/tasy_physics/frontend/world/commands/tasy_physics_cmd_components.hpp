#pragma once

#include <tasy_entity.hpp>
//#include <hamilton/tasy_vec.hpp>
#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy 
{
	/**
	Command to adds a collider to an entity.
	*/
	struct add_collider_cmd {
		entity_id entity;
		geometry geo;
	};
}