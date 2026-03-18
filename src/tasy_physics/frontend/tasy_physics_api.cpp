#include "tasy_physics_api.hpp"

#include <iostream>

namespace tasy {

	void physics_api::create_world(physics_engine& physics_engine)
	{
		physics_engine.create_scene();
	}

	void physics_api::destroy_world(physics_engine& physics_engine)
	{
		physics_engine.destroy_scene();
	}
}
