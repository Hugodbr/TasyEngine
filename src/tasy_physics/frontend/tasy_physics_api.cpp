#include "tasy_physics_api.hpp"

#include <iostream>

namespace tasy {

	// PUBLIC
	void physics_api::create_world(physics_engine& physics_engine)
	{
		physics_engine.create_scene();
	}

	void physics_api::destroy_world(physics_engine& physics_engine)
	{
		physics_engine.destroy_scene();
	}

	void physics_api::add_rb_static_cmp(ecs& ecs, entity ent, physics_world &pw)
	{
		if (!has_rigidbody(ecs, ent)) {
			physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);

			rigidbody_static rs;
			ecs.add_component(ecs::RB_STATIC_CMP_ID, ent, rs);

			add_rb_static_cmd cmd;
			cmd.entity = ent;
			// TODO other data
			pw.add_rb_static_cmd_buffer.push_back(cmd);
		}
		else {
			std::cout << "Already has RB" << std::endl;
		}
	}

	void physics_api::add_box_collider_cmp(ecs& ecs, entity ent, physics_world &pw)
	{
		physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);

		collider_box cb;
		ecs.add_component(ecs::BOX_COLLIDER_CMP_ID, ent, cb);

		add_collider_cmd cmd;
		cmd.entity = ent;
		cmd.geo_type = geometry_type::BOX;
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	// PRIVATE
	void physics_api::add_actor_cmp(tasy::ecs& ecs, ecs::cmp_ids cmp_id, tasy::entity ent)
	{
		actor a(nullptr);

		if (!ecs.has_component(cmp_id, ent)) {
			ecs.add_component(cmp_id, ent, a);
		}
	}

	bool physics_api::has_rigidbody(ecs& ecs, entity ent)
	{
		return (ecs.has_component(ecs::RB_STATIC_CMP_ID   , ent)
			 || ecs.has_component(ecs::RB_DYNAMIC_CMP_ID  , ent)
			 || ecs.has_component(ecs::RB_KINEMATIC_CMP_ID, ent));
	}
}
