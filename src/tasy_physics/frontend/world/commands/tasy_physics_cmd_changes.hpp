#pragma once

#include <tasy_entity.hpp>
#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>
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

	/**
	Changes the acceleration of a PhysX entity
	*/
	struct acceleration_change_cmd {
		entity entity;
		vec3<float> acc;
	};

	/**
	Change the orientation of a PhysX entity
	*/
	struct orientation_change_cmd {
		entity entity;
		quaternion_f32 ori;
	};

	/**
	Change the rotation in world space
	*/
	struct rotation_world_change_cmd {
		entity entity;
		vec3<float> rot_world;
	};

	/**
	Change the rotation acceleration in world space
	*/
	struct acc_rotation_world_change_cmd {
		entity entity;
		vec3<float> acc_rot_world;
	};

	/**
	Changes the scale of a PhysX entity
	*/
	struct scale_change_cmd {
		entity entity;
		vec3<float> scl;
	};

	/**
	Changes the collider of a PhysX entity
	*/
	struct collider_change_cmd {

		collider_change_cmd(entity ent, geometry_type gt, const collider_box& cb_)
			: entity(ent), type(gt), cb(cb_)
		{
			assert(type == cb.type && "[collider_change_cmd:box] Collider change doesnt match geometry type");
		}
		collider_change_cmd(entity ent, geometry_type gt, const collider_sphere& cs_)
			: entity(ent), type(gt), cs(cs_)
		{
			assert(type == cs.type && "[collider_change_cmd:sphere] Collider change doesnt match geometry type");
		}
		collider_change_cmd(entity ent, geometry_type gt, const collider_capsule& cc_)
			: entity(ent), type(gt), cc(cc_)
		{
			assert(type == cc.type && "[collider_change_cmd:capsule] Collider change doesnt match geometry type");
		}

		entity entity;
		geometry_type type;

		union {
			collider_box cb;
			collider_sphere cs;
			collider_capsule cc;
		};

	};

	/**
	Changes the sensor of a PhysX entity
	*/
	struct sensor_change_cmd {

		sensor_change_cmd(entity ent, geometry_type gt, const sensor_box& cb_)
			: entity(ent), type(gt), cb(cb_)
		{
			assert(type == cb.type && "[sensor_change_cmd:box] Sensor change doesnt match geometry type");
		}
		sensor_change_cmd(entity ent, geometry_type gt, const sensor_sphere& cs_)
			: entity(ent), type(gt), cs(cs_)
		{
			assert(type == cs.type && "[sensor_change_cmd:sphere] Sensor change doesnt match geometry type");
		}
		sensor_change_cmd(entity ent, geometry_type gt, const sensor_capsule& cc_)
			: entity(ent), type(gt), cc(cc_)
		{
			assert(type == cc.type && "[sensor_change_cmd:capsule] Sensor change doesnt match geometry type");
		}

		entity entity;
		geometry_type type;

		union {
			sensor_box cb;
			sensor_sphere cs;
			sensor_capsule cc;
		};

	};

	/*
	* Change the mass of a PhysX entity
	* NOTE: A lo mejor que se cambie la masa afecta a otros calculos no se si habria que enlazar de alguna manera
	*/
	struct mass_change_cmd {
		entity entity;
		float mass;
	};

	struct material_change_cmd {
		material_change_cmd(entity ent, float sf, float df, float r) : entity(ent), static_friction(sf), dynamic_friction(df), restitution(r) {}

		entity entity;
		float static_friction;
		float dynamic_friction;
		float restitution;
	};

	struct damping_change_cmd {
		entity entity;
		float linear;
		float angular;
	};

	struct max_velocity_change_cmd {
		entity entity;
		float max_linear_velocity = -1.0f;
		float max_angular_velocity = -1.0f;
	};

	enum class EntityChangeType {
		ADD,
		REMOVE,
		DESTROY,
		NONE
	};
	/*
	* Change entity presence at the physical world
	*/
	struct entity_change_cmd {
		entity entity;
		EntityChangeType action = EntityChangeType::NONE;
	};

}