#pragma once
// #include "tasy_physics_engine.hpp"
#include <tasy_any_vector.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <frontend/tasy_physics_system.hpp>
#include <backend/tasy_physics_engine.hpp>


using scene_id_t = uint8_t;
using scene = scene_id_t;

namespace tasy {

	class physics_api {

	public:
		// Creates as physical world associated to a scene in the physics_worlds container
		// If the scene already has a physical world does nothing
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene
		static void destroy_world(physics_engine& physics_engine);

		// 
		// static void add_collider_request();

	};

}