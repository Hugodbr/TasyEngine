#pragma once

#include <tasy_any_vector.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <frontend/tasy_physics_system.hpp>
#include <frontend/types/tasy_physics_geometries.hpp>
#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>
#include <frontend/types/tasy_physics_force_modes.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <backend/tasy_physics_engine.hpp>

namespace tasy {

	enum RigidBodyType {
		STATIC = 0,
		DYNAMIC = 1,
		KINEMATIC = 2
	};

	class physics_api {

	public:
		// Creates as physical world associated to a scene in the physics_worlds container
		// If the scene already has a physical world does nothing
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene
		static void destroy_world(physics_engine& physics_engine);

		// --- RIGIDBODY ---
		static void add_rb_static_cmp(ecs& ecs, entity ent, physics_world &pw);

		//SUGERENCIA PARA RECOGER TODOS LOS RBs
		//static void add_rb_cmp(ecs& ecs, entity ent, physics_world& pw, RigidBodyType rb_type);

		// --- COLLIDERS ---
		//Box shape
		static void add_box_collider_cmp(ecs& ecs, entity ent, physics_world &pw);
		//Sphere shape
		static void add_sphere_collider_cmp(ecs& ecs, entity ent, physics_world& pw);
		//Capsule shape
		static void add_capsule_collider_cmp(ecs& ecs, entity ent, physics_world& pw);
		//Plane shape
		static void add_plane_collider_cmp(ecs& ecs, entity ent, physics_world& pw);

		// --- FORCES ---
		static void add_force_cmp(ecs& ecs, entity ent, physics_world &pw, tasy::vec3<float> force, tasy::force_mode fm);

		// --- MOVEMENT METHODS FOR KINEMATIC ---
		// To change position
		//static void set_position_cmp(ecs& ecs, entity ent, physics_world& pw, Vector3 newPos);

		// To change speed
		//static void set_speed_cmp(ecs& ecs, entity ent, physics_world& pw, Vector3 newSpeed);

		// To change orientation
		//static void set_orientation_cmp(ecs& ecs, entity ent, physics_world& pw, Quaternion newOri);

	private:
		static void add_actor_cmp(ecs& ecs, ecs::cmp_ids cmp_id, entity ent);

		static bool has_rigidbody(ecs& ecs, entity ent);

		//static bool has_actor(ecs& ecs, entity ent);

		//Posibles metodos que el usuario podria necesitar
		/*  // GENERAL
			add_rigidbody (dyn, static, kinematic)
			add_type_collider (box, sphere(?) O un (add_collider(ecs, entity, physics_world, geometry_type...))
			add_actor

			// GETTERS Y SETTERS
			set_position
			set_velocity
			set_orientation
			get_position
			get_velocity
			get_orientation
		    set_mass

			// FUERZAS
			add_force
			add_velocity
			add_torque

		*/

	};

}