#pragma once

#include <tasy_entity.hpp>

#include <frontend/types/tasy_physics_geometries.hpp>

#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>


namespace tasy 
{
	/**
	Command to add a collider to an entity.
	*/
	struct add_collider_cmd {

		add_collider_cmd(entity ent, geometry_type gt, const collider_box& cb_)
			: entity(ent), type(gt), cb(cb_)
		{
			assert(type == cb.type && "[add_collider_cmd:box] Collider add doesnt match geometry type");
		}
		add_collider_cmd(entity ent, geometry_type gt, const collider_sphere& cs_)
			: entity(ent), type(gt), cs(cs_)
		{
			assert(type == cs.type && "[add_collider_cmd:sphere] Collider add doesnt match geometry type");
		}
		add_collider_cmd(entity ent, geometry_type gt, const collider_capsule& cc_)
			: entity(ent), type(gt), cc(cc_)
		{
			assert(type == cc.type && "[add_collider_cmd:capsule] Collider add doesnt match geometry type");
		}
		add_collider_cmd(entity ent, geometry_type gt, const collider_plane& cp_)
			: entity(ent), type(gt), cp(cp_)
		{
			assert(type == cp.type && "[add_collider_cmd:capsule] Collider add doesnt match geometry type");
		}

		entity entity;
		geometry_type type;
		bool is_trigger = false;

		union {
			collider_box cb;
			collider_sphere cs;
			collider_capsule cc;
			collider_plane cp;
		};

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
