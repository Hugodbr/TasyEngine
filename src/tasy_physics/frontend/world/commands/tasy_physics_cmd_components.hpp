#pragma once

#include <tasy_entity.hpp>

#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy 
{
	/**
	Command to add a collider to an entity.
	*/
	struct add_collider_cmd {
		entity entity;
		geometry_type geo_type;
	};
	/**
	Command to add a rigidbody static component to an entity.
	*/
	struct add_rb_static_cmd {
		entity entity;
		// more data
	};

	/*
	* Command to add a rigidbody dynamic to an entity
	*/
	struct add_rb_dynamic_cmd {
		entity entity;
		float mass;
		
	};

	/*
	* Command to add a rigidbody kinematic to an entity
	*/
	struct add_rb_kinematic_cmd {
		entity entity;
		tasy::vec3<float> position;
		tasy::vec3<float> rotation;
	};

}
