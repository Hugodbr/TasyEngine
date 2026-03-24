#pragma once

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>
#include <frontend/types/tasy_physics_geometries.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>


namespace tasy 
{
	/**
	Changes the position of a PhysX entity
	*/
	struct position_change_cmd {
		entity entity;
		vec3<float> pos;
	};

	/**
	Changes the velocity of a PhysX entity
	*/
	struct velocity_change_cmd {
		entity entity;
		vec3<float> vel;
	};

	/*
	* Change the orientation of a PhysX entity
	*/

	/**
	Changes the collider of a PhysX entity
	*/
	struct collider_change_cmd {
		entity entity;
		geometry_type type;
		union {
			collider_box cb;
			collider_sphere cs;
			collider_capsule cc;
			collider_plane cp;
		};
	};

}