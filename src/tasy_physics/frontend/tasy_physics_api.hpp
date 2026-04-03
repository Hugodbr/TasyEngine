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

	class physics_api {

	public:
		// Creates as physical world associated to a scene in the physics_worlds container
		// If the scene already has a physical world does nothing
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene
		static void destroy_world(physics_engine& physics_engine);
		static void update_now(ecs& ecs, physics_world& pw, physics_system& physics_system);

		// --- RIGIDBODY ---
		// User adds the rb component with default configuration and maybe configuring next after adding to the entity.
		static void add_rb_cmp(ecs& ecs, entity ent, physics_world &pw, RigidBodyType rb_type);
		// If the component is created and configured, and THEN passed as parameter when adding the rb component.
		static void add_rb_static_cmp(ecs& ecs, entity ent, physics_world &pw, rigidbody_static& rs_cmp);
		static void add_rb_dynamic_cmp(ecs& ecs, entity ent, physics_world &pw, rigidbody_dynamic& rd_cmp);
		static void add_rb_kinematic_cmp(ecs& ecs, entity ent, physics_world &pw, rigidbody_kinematic& rk_cmp);

		//SUGERENCIA PARA RECOGER TODOS LOS RBs
		//static void add_rb_cmp(ecs& ecs, entity ent, physics_world& pw, RigidBodyType rb_type);

		// --- COLLIDERS ---
		static void add_collider_cmp(ecs& ecs, entity ent, physics_world &pw, geometry_type geo_type);
		//Box shape
		static void add_box_collider_cmp(ecs& ecs, entity ent, physics_world &pw, collider_box cb_cmp);
		//Sphere shape
		static void add_sphere_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_sphere cs_cmp);
		//Capsule shape
		static void add_capsule_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_capsule cc_cmp);
		//Plane shape
		static void add_plane_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_plane cp_cmp);

		// --- FORCES ---
		static void add_force(ecs& ecs, entity ent, physics_world &pw, tasy::vec3<float> force, tasy::force_mode fm);
		static void add_torque(ecs& ecs, entity ent, physics_world &pw, tasy::vec3<float> torque, tasy::force_mode fm);

	private:

		//static bool has_rigidbody(ecs& ecs, entity ent);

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