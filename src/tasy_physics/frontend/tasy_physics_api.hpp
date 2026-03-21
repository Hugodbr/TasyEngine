#pragma once

#include <tasy_any_vector.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <frontend/tasy_physics_system.hpp>
#include <frontend/types/tasy_physics_geometries.hpp>
#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>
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

		// 
		static void add_rb_static_cmp(ecs& ecs, entity ent, physics_world &pw);
		//
		static void add_box_collider_cmp(ecs& ecs, entity ent, physics_world &pw);

	private:
		static void add_actor_cmp(ecs& ecs, ecs::cmp_ids cmp_id, entity ent);

		static bool has_rigidbody(ecs& ecs, entity ent);
	};

}