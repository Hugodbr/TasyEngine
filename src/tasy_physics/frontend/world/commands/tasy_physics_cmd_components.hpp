#pragma once

#include <tasy_entity.hpp>

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy 
{
	/**
	Command to add a collider to an entity.
	*/
	struct add_collider_cmd {
		entity_id entity;
		geometry_desc geo_desc;
	};
	/**
	Command to add a rigidbody static component to an entity.
	*/
	struct add_rb_static_cmd {
		entity_id entity;
		// more data
	};

}
