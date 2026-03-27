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

	//void physics_api::add_rb_cmp(ecs& ecs, entity ent, physics_world& pw, RigidBodyType rb_type)
	//{
	//	if (!has_rigidbody(ecs, ent)) {
	//		//if (!has_actor(ecs, ent))
	//		//{
	//		//	physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);
	//		//}
	//		//else
	//		//{
	//		//	std::cout << "Already has Actor" << std::endl;
	//		//}

	//		switch (rb_type)
	//		{
	//		case tasy::STATIC:
	//			rigidbody_static rs;
	//			ecs.add_component(ecs::RB_STATIC_CMP_ID, ent, rs);

	//			add_rb_static_cmd cmd;
	//			cmd.entity = ent;
	//			// TODO other data
	//			pw.add_rb_static_cmd_buffer.push_back(cmd);

	//			break;
	//		case tasy::DYNAMIC:
	//			rigidbody_dynamic rd,
	//			ecs.add_component(ecs::RB_DYNAMIC_CMP_ID, ent, rd);

	//			add_rb_dynamic_cmd cmd;
	//			cmd.entity = ent;
	//			// TODO other data
	//			pw.add_rb_dynamic_cmd_buffer.push_back(cmd);

	//			break;
	//		case tasy::KINEMATIC:
	//			rigidbody_kinematic rk,
	//			ecs.add_component(ecs::RB_KINEMATIC_CMP_ID, ent, rk);

	//			add_rb_kinematic_cmd cmd;
	//			cmd.entity = ent;
	//			// TODO other data
	//			pw.add_rb_kinematic_cmd_buffer.push_back(cmd);

	//			break;
	//		default:
	//			break;
	//		}
	//	}
	//	else {
	//		std::cout << "Already has RB" << std::endl;
	//	}
	//}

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

	void physics_api::add_sphere_collider_cmp(ecs& ecs, entity ent, physics_world& pw)
	{
		physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);

		collider_sphere cs;
		ecs.add_component(ecs::SPHERE_COLLIDER_CMP_ID, ent, cs);

		add_collider_cmd cmd;
		cmd.entity = ent;
		cmd.geo_type = geometry_type::SPHERE;
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_capsule_collider_cmp(ecs& ecs, entity ent, physics_world& pw)
	{
		physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);

		collider_sphere cs;
		ecs.add_component(ecs::CAPSULE_COLLIDER_CMP_ID, ent, cs);

		add_collider_cmd cmd;
		cmd.entity = ent;
		cmd.geo_type = geometry_type::CAPSULE;
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_plane_collider_cmp(ecs& ecs, entity ent, physics_world& pw)
	{
		physics_api::add_actor_cmp(ecs, ecs::ACTOR_CMP_ID, ent);

		collider_sphere cs;
		ecs.add_component(ecs::PLANE_COLLIDER_CMP_ID, ent, cs);

		add_collider_cmd cmd;
		cmd.entity = ent;
		cmd.geo_type = geometry_type::PLANE;
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_force_cmp(ecs& ecs, entity ent, physics_world& pw, tasy::vec3<float> force, tasy::force_mode fm)
	{
		(void)ecs; //Quitar esto cuando se vaya a usar ecs

		add_force_cmd cmd;
		cmd.entity = ent;
		cmd.force = force;
		cmd.f_m = fm;
		pw.add_force_cmd_buffer.push_back(cmd);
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

	//bool physics_api::has_actor(ecs& ecs, entity ent)
	//{
	//	return (ecs.has_component(ecs::ACTOR_CMP_ID, ent));
	//}
}
