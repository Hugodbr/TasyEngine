#pragma once

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>
#include <frontend/types/tasy_physics_geometries.hpp>


namespace tasy 
{
	/**
	Changes the position of a PhysX entity
	*/
	struct position_change_cmd {
		entity_id entity;
		vec3<float> pos;
	};

	/**
	Changes the velocity of a PhysX entity
	*/
	struct velocity_change_cmd {
		entity_id entity;
		vec3<float> vel;
	};

	/**
	Changes the collider of a PhysX entity
	*/
	struct collider_box_change_cmd {
		entity_id entity;
		vec2_f32 half_extents;
		vec2_f32 offset;
	};

}