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
	void physics_api::update_now(ecs& ecs, physics_world& pw, physics_system& physics_system)
	{
		physics_system.force_update(ecs, pw);
	}

	void physics_api::add_rb_cmp(ecs& ecs, entity ent, physics_world& pw, RigidBodyType rb_type)
	{
		switch (rb_type) {
		case RigidBodyType::STATIC:
		{
			rigidbody_static rs_cmp;
			add_rb_static_cmp(ecs, ent, pw, rs_cmp);
			break;
		}
		case RigidBodyType::DYNAMIC:
		{
			rigidbody_dynamic rd_cmp;
			add_rb_dynamic_cmp(ecs, ent, pw, rd_cmp);
			break;
		}
		case RigidBodyType::KINEMATIC:
		{
			rigidbody_kinematic rk_cmp;
			add_rb_kinematic_cmp(ecs, ent, pw, rk_cmp);
			break;
		}
		}
	}

	void physics_api::add_rb_static_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_static& rs_cmp)
	{
		ecs.add_component(ecs::RB_STATIC_CMP_ID, ent, rs_cmp);

		add_rb_static_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_static_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_rb_dynamic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_dynamic& rd_cmp)
	{
		ecs.add_component(ecs::RB_DYNAMIC_CMP_ID, ent, rd_cmp);

		add_rb_dynamic_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_dynamic_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_rb_kinematic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_kinematic& rk_cmp)
	{
		ecs.add_component(ecs::RB_KINEMATIC_CMP_ID, ent, rk_cmp);

		add_rb_kinematic_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_kinematic_cmd_buffer.push_back(cmd);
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

	void physics_api::add_collider_cmp(ecs& ecs, entity ent, physics_world& pw, geometry_type geo_type)
	{
		switch (geo_type) {
		case geometry_type::BOX:
		{
			collider_box cb_cmp;
			add_box_collider_cmp(ecs, ent, pw, cb_cmp);
			break;
		}
		case geometry_type::SPHERE:
		{
			collider_sphere cs_cmp;
			add_sphere_collider_cmp(ecs, ent, pw, cs_cmp);
			break;
		}
		case geometry_type::CAPSULE:
		{
			collider_capsule cc_cmp;
			add_capsule_collider_cmp(ecs, ent, pw, cc_cmp);
			break;
		}
		case geometry_type::PLANE:
		{
			collider_plane cp_cmp;
			add_plane_collider_cmp(ecs, ent, pw, cp_cmp);
			break;
		}
		}
	}

	void physics_api::add_box_collider_cmp(ecs& ecs, entity ent, physics_world &pw, collider_box cb_cmp)
	{
		ecs.add_component(ecs::BOX_COLLIDER_CMP_ID, ent, cb_cmp);

		add_collider_cmd cmd(ent, cb_cmp.type, cb_cmp);
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_sphere_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_sphere cs_cmp)
	{
		ecs.add_component(ecs::SPHERE_COLLIDER_CMP_ID, ent, cs_cmp);

		add_collider_cmd cmd(ent, cs_cmp.type, cs_cmp);
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_capsule_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_capsule cc_cmp)
	{
		ecs.add_component(ecs::CAPSULE_COLLIDER_CMP_ID, ent, cc_cmp);

		add_collider_cmd cmd(ent, cc_cmp.type, cc_cmp);
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_plane_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_plane cp_cmp)
	{
		ecs.add_component(ecs::PLANE_COLLIDER_CMP_ID, ent, cp_cmp);

		add_collider_cmd cmd(ent, cp_cmp.type, cp_cmp);
		pw.add_collider_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_force(ecs& ecs, entity ent, physics_world& pw, tasy::vec3<float> force, tasy::force_mode fm)
	{
		(void)ecs; //Quitar esto cuando se vaya a usar ecs

		add_force_cmd cmd;
		cmd.entity = ent;
		cmd.force = force;
		cmd.f_m = fm;
		pw.add_force_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_torque(ecs& ecs, entity ent, physics_world& pw, tasy::vec3<float> torque, tasy::force_mode fm)
	{
		(void)ecs; //Quitar esto cuando se vaya a usar ecs

		add_torque_cmd cmd;
		cmd.entity = ent;
		cmd.torque = torque;
		cmd.f_m = fm;
		pw.add_torque_cmd_buffer.push_back(cmd);
	}

	// PRIVATE

	//bool physics_api::has_rigidbody(ecs& ecs, entity ent)
	//{
	//	return (ecs.has_component(ecs::RB_STATIC_CMP_ID   , ent)
	//		 || ecs.has_component(ecs::RB_DYNAMIC_CMP_ID  , ent)
	//		 || ecs.has_component(ecs::RB_KINEMATIC_CMP_ID, ent));
	//}

	//bool physics_api::has_actor(ecs& ecs, entity ent)
	//{
	//	return (ecs.has_component(ecs::ACTOR_CMP_ID, ent));
	//}
}
