#include "tasy_physics_api.hpp"

#include <iostream>
#include <string>
#include <algorithm>
#include <tasy_error.hpp>

namespace tasy {

	void physics_api::create_world(physics_engine& physics_engine)
	{
		physics_engine.create_scene();
	}

	void physics_api::destroy_world(physics_engine& physics_engine)
	{
		physics_engine.destroy_scene();
	}

	void physics_api::mark_to_destroy_physical_entity(ecs& ecs, entity entity, physics_world& pw)
	{
#ifdef _DEBUG
		std::cout << "Marked to destroy physical entity" << std::endl;
#endif // _DEBUG

		entity_change_cmd cmd;
		cmd.entity = entity;
		cmd.action = EntityChangeType::DESTROY;
		pw.entity_change_cmd_buffer.push_back(cmd);

		if (ecs.has_component(ecs::BOX_COLLIDER_CMP_ID, entity)) {
			ecs.erase<tasy::collider_box>(ecs::BOX_COLLIDER_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Box collider component erased? " << (!ecs.has_component(ecs::BOX_COLLIDER_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}
		else if (ecs.has_component(ecs::CAPSULE_COLLIDER_CMP_ID, entity)) {
			ecs.erase<tasy::collider_capsule>(ecs::CAPSULE_COLLIDER_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Capsule collider component erased? " << (!ecs.has_component(ecs::CAPSULE_COLLIDER_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}
		else if (ecs.has_component(ecs::SPHERE_COLLIDER_CMP_ID, entity)) {
			ecs.erase<tasy::collider_sphere>(ecs::SPHERE_COLLIDER_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Sphere collider component erased? " << (!ecs.has_component(ecs::SPHERE_COLLIDER_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}

		if (ecs.has_component(ecs::BOX_SENSOR_CMP_ID, entity)) {
			ecs.erase<tasy::sensor_box>(ecs::BOX_SENSOR_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Box sensor component erased? " << (!ecs.has_component(ecs::BOX_SENSOR_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}
		else if (ecs.has_component(ecs::CAPSULE_SENSOR_CMP_ID, entity)) {
			ecs.erase<tasy::sensor_capsule>(ecs::CAPSULE_SENSOR_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Capsule sensor component erased? " << (!ecs.has_component(ecs::CAPSULE_SENSOR_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}
		else if (ecs.has_component(ecs::SPHERE_COLLIDER_CMP_ID, entity)) {
			ecs.erase<tasy::sensor_sphere>(ecs::SPHERE_COLLIDER_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Sphere sensor component erased? " << (!ecs.has_component(ecs::SPHERE_SENSOR_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}

		if (ecs.has_component(ecs::PHYSICS_MATERIAL_CMP_ID, entity)) {
			ecs.erase<tasy::physics_material>(ecs::PHYSICS_MATERIAL_CMP_ID, entity);
#ifdef _DEBUG
			std::cout << "Material component erased? " << (!ecs.has_component(ecs::PHYSICS_MATERIAL_CMP_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}

		if (ecs.has_component(ecs::COLLISION_ID, entity)) {
			ecs.erase<tasy::collision>(ecs::COLLISION_ID, entity);
#ifdef _DEBUG
			std::cout << "Collision component erased? " << (!ecs.has_component(ecs::COLLISION_ID, entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}


	}

	void physics_api::mark_to_remove_physical_entity_from_world(entity entity, physics_world& pw)
	{
		entity_change_cmd cmd;
		cmd.entity = entity;
		cmd.action = EntityChangeType::REMOVE;
		pw.entity_change_cmd_buffer.push_back(cmd);
	}

	void physics_api::mark_to_add_physical_entity_to_world(entity entity, physics_world& pw)
	{
		entity_change_cmd cmd;
		cmd.entity = entity;
		cmd.action = EntityChangeType::ADD;
		pw.entity_change_cmd_buffer.push_back(cmd);
	}

	std::pair<vec3_f32, quaternion_f32> physics_api::get_next_kinematic_transform(physics_system& physics_system, entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp)
	{
		return physics_system.get_next_kinematic_transform(entity, delta_time, pos_cmp, vel_cmp, ori_cmp, acc_cmp, rb_kin_cmp);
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
			rigidbody_static rs_cmp = make_rigidbody_static_default();
			add_rb_static_cmp(ecs, ent, pw, rs_cmp);
			break;
		}
		case RigidBodyType::DYNAMIC:
		{
			rigidbody_dynamic rd_cmp = make_rigidbody_dynamic_default();
			add_rb_dynamic_cmp(ecs, ent, pw, rd_cmp);
			break;
		}
		case RigidBodyType::KINEMATIC:
		{
			rigidbody_kinematic rk_cmp = make_rigidbody_kinematic_default();
			add_rb_kinematic_cmp(ecs, ent, pw, rk_cmp);
			break;
		}
		default:
			tasy::debugbreak_fail_message("[physics_api::add_rb_cmp] Entity " + std::to_string(ent) + " is trying to add a rigidbody component with an invalid type!");
		}
	}

	void physics_api::add_rb_static_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_static& rs_cmp)
	{
		ecs.add_component(ecs::RB_STATIC_CMP_ID, ent, rs_cmp);

		if (!ecs.has_component(ecs::VELOCITY_CMP_ID, ent)) {
			ecs.add_component<velocity>(ecs::VELOCITY_CMP_ID, ent);
		}

		add_rb_static_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_static_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_rb_dynamic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_dynamic& rd_cmp)
	{
		ecs.add_component(ecs::RB_DYNAMIC_CMP_ID, ent, rd_cmp);

		if (!ecs.has_component(ecs::VELOCITY_CMP_ID, ent)) {
			auto vel = tasy::velocity();
			ecs.add_component<velocity>(ecs::VELOCITY_CMP_ID, ent, vel);
		}
		// SHOULD BE READ ONLY
		if (!ecs.has_component(ecs::ACCELERATION_CMP_ID, ent)) {
			auto acc = tasy::acceleration();
			ecs.add_component<acceleration>(ecs::ACCELERATION_CMP_ID, ent, acc);
		}

		add_rb_dynamic_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_dynamic_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_rb_kinematic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_kinematic& rk_cmp)
	{
		ecs.add_component(ecs::RB_KINEMATIC_CMP_ID, ent, rk_cmp);

		if (!ecs.has_component(ecs::VELOCITY_CMP_ID, ent)) {
			auto vel = tasy::velocity();
			ecs.add_component<velocity>(ecs::VELOCITY_CMP_ID, ent, vel);
		}
		if (!ecs.has_component(ecs::ACCELERATION_CMP_ID, ent)) {
			auto acc = tasy::acceleration();
			ecs.add_component<acceleration>(ecs::ACCELERATION_CMP_ID, ent, acc);
		}

		add_rb_kinematic_cmd cmd;
		cmd.entity = ent;
		pw.add_rb_kinematic_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_collider_cmp(ecs& ecs, entity ent, physics_world& pw, geometry_type geo_type, vec3_f32 aabb, bool sensor)
	{
		const auto& sc = ecs.find<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ent);
		//std::cout << "scale en add collider: " << sc.scale << std::endl;


		switch (geo_type) {
		case geometry_type::BOX:
		{
			// MULTIPLY BY SCALE
			vec3_f32 half_extents = aabb * sc.scale / 2.0f;

			if (!sensor) {
				collider_box cb_cmp = make_collider_box_default();
				cb_cmp.half_extends = half_extents;
#ifdef _DEBUG
				//std::cout << "half_extends add collider: " << cb_cmp.half_extends << std::endl;
#endif // _DEBUG
				add_box_collider_cmp(ecs, ent, pw, cb_cmp);
			}
			else {
				sensor_box sb_cmp = make_sensor_box_default();
				sb_cmp.half_extends = half_extents;
#ifdef _DEBUG
				//std::cout << "half_extends add sensor: " << sb_cmp.half_extends << std::endl;
#endif // _DEBUG
				add_box_sensor_cmp(ecs, ent, pw, sb_cmp);
			}

			break;
		}
		case geometry_type::SPHERE:
		{
			// MULTIPLY BY SCALE
			// Sphere takes height as reference to radius
			float radius = aabb.y() * sc.scale.y() / 2.0f;

			if (!sensor) {
				collider_sphere cs_cmp = make_collider_sphere_default();
				cs_cmp.radius = radius;
#ifdef _DEBUG
				//std::cout << "radius add collider: " << cs_cmp.radius << std::endl;
#endif // _DEBUG
				add_sphere_collider_cmp(ecs, ent, pw, cs_cmp);
			}
			else {
				sensor_sphere ss_cmp = make_sensor_sphere_default();
				ss_cmp.radius = radius;
#ifdef _DEBUG
				//std::cout << "radius add sensor: " << ss_cmp.radius << std::endl;
#endif // _DEBUG
				add_sphere_sensor_cmp(ecs, ent, pw, ss_cmp);
			}

			break;
		}
		case geometry_type::CAPSULE:
		{
			vec3_f32 real_size = aabb * sc.scale;
			float width = real_size.x();
			float height = real_size.y();
			float depth = real_size.z();

			float radius = std::max(width / 2.0f, depth / 2.0f);
			float half_height = height - 2 * radius;

			if (!sensor) {
				collider_capsule cc_cmp = make_collider_capsule_default();
				cc_cmp.radius = radius;
				cc_cmp.half_height = half_height;
#ifdef _DEBUG
				//std::cout << "radius capsule add collider: " << cc_cmp.radius << std::endl;
				//std::cout << "half_height capsule add collider: " << cc_cmp.half_height << std::endl;
#endif // _DEBUG
				add_capsule_collider_cmp(ecs, ent, pw, cc_cmp);			
			}
			else {
				sensor_capsule sc_cmp = make_sensor_capsule_default();
				sc_cmp.radius = radius;
				sc_cmp.half_height = half_height;
#ifdef _DEBUG
				//std::cout << "radius capsule add collider: " << cc_cmp.radius << std::endl;
				//std::cout << "half_height capsule add collider: " << cc_cmp.half_height << std::endl;
#endif // _DEBUG
				add_capsule_sensor_cmp(ecs, ent, pw, sc_cmp);
			}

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

	void physics_api::remove_collider_shape(entity ent, physics_engine& physics_engine)
	{
		physics_engine.detach_shape(ent, false);
	}

	void physics_api::remove_sensor_shape(entity ent, physics_engine& physics_engine)
	{
		physics_engine.detach_shape(ent, true);
	}

	void physics_api::add_box_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_box sb_cmp)
	{
		ecs.add_component(ecs::BOX_SENSOR_CMP_ID, ent, sb_cmp);

		add_sensor_cmd cmd(ent, sb_cmp.type, sb_cmp);
		pw.add_sensor_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_sphere_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_sphere ss_cmp)
	{
		ecs.add_component(ecs::SPHERE_SENSOR_CMP_ID, ent, ss_cmp);

		add_sensor_cmd cmd(ent, ss_cmp.type, ss_cmp);
		pw.add_sensor_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_capsule_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_capsule sc_cmp)
	{
		ecs.add_component(ecs::CAPSULE_SENSOR_CMP_ID, ent, sc_cmp);

		add_sensor_cmd cmd(ent, sc_cmp.type, sc_cmp);
		pw.add_sensor_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_default_material_cmp(ecs& ecs, entity ent, physics_world& pw)
	{
		physics_material pm_cmp = make_material_default();
		physics_api::add_material_cmp(ecs, ent, pw, pm_cmp);
	}

	void physics_api::add_material_cmp(ecs& ecs, entity ent, physics_world& pw, const physics_material& pm_cmp)
	{
		ecs.add_component(ecs::PHYSICS_MATERIAL_CMP_ID, ent, pm_cmp);

		add_material_cmd cmd(ent, pm_cmp);
		pw.add_material_cmd_buffer.push_back(cmd);
	}

	void physics_api::remove_material(entity ent, physics_engine& physics_engine)
	{
		physics_engine.delete_material(ent);
	}

	void physics_api::add_force(entity ent, physics_world& pw, tasy::vec3<float> force, tasy::force_mode fm)
	{
		add_force_cmd cmd;
		cmd.entity = ent;
		cmd.force = force;
		cmd.f_m = fm;
		pw.add_force_cmd_buffer.push_back(cmd);
	}

	void physics_api::add_torque(entity ent, physics_world& pw, tasy::vec3<float> torque, tasy::force_mode fm)
	{
		add_torque_cmd cmd;
		cmd.entity = ent;
		cmd.torque = torque;
		cmd.f_m = fm;
		pw.add_torque_cmd_buffer.push_back(cmd);
	}

	void physics_api::clear_forces_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt)
	{
		clear_force_cmd cmd;
		cmd.entity = ent;
		cmd.f_m = fmt;
		pw.clear_force_cmd_buffer.push_back(cmd);
	}

	void physics_api::clear_all_forces_types(entity ent, physics_world& pw)
	{
		clear_force_cmd cmd;
		cmd.entity = ent;
		cmd.f_m = force_mode_type::ALL;
		pw.clear_force_cmd_buffer.push_back(cmd);
	}

	void physics_api::clear_torques_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt)
	{
		clear_torque_cmd cmd;
		cmd.entity = ent;
		cmd.f_m = fmt;
		pw.clear_torque_cmd_buffer.push_back(cmd);
	}

	void physics_api::clear_all_torques_types(entity ent, physics_world& pw)
	{
		clear_torque_cmd cmd;
		cmd.entity = ent;
		cmd.f_m = force_mode_type::ALL;
		pw.clear_torque_cmd_buffer.push_back(cmd);
	}

	void physics_api::lock_axis(entity ent, bool state, Axis_Lock lock, physics_engine& physics_engine)
	{
		physics_engine.lock_axis(ent, state, lock);
	}

	void physics_api::set_gravity_active(entity ent, bool active, physics_engine& physics_engine)
	{
		physics_engine.set_gravity_active_for_rb_dynamic(ent, active);
	}

	bool physics_api::check_raycast(physics_engine& physics_engine, const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance)
	{
		return physics_engine.check_raycast(origin, dir, distance, hitEntity, hitDistance);
	}

	bool physics_api::check_sphere_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities)
	{
		return physics_engine.check_sphere_overlap(center, radius, hitEntities);
	}

	bool physics_api::check_box_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities)
	{
		return physics_engine.check_box_overlap(center, halfSide, hitEntities);
	}

	bool physics_api::check_capsule_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities)
	{
		return physics_engine.check_capsule_overlap(center, radius, halfHeight, hitEntities);
	}

	void physics_api::set_mass(entity ent, physics_world& pw, float mass)
	{
		mass_change_cmd cmd;
		cmd.entity = ent;
		cmd.mass = mass;

		pw.mass_change_cmd_buffer.push_back(cmd);
	}

	void physics_api::set_linear_damping(entity ent, physics_world& pw, float lDamping)
	{
		damping_change_cmd cmd;
		cmd.entity = ent;
		cmd.linear = lDamping;

		pw.damping_change_cmd_buffer.push_back(cmd);
	}

	void physics_api::set_angular_damping(entity ent, physics_world& pw, float aDamping)
	{
		damping_change_cmd cmd;
		cmd.entity = ent;
		cmd.angular = aDamping;

		pw.damping_change_cmd_buffer.push_back(cmd);
	}

	void physics_api::set_max_linear_velocity(entity ent, physics_world& pw, float maxLVel)
	{
		max_velocity_change_cmd cmd;
		cmd.entity = ent;
		cmd.max_linear_velocity = maxLVel;

		pw.max_velocity_change_cmd_buffer.push_back(cmd);
	}

	void physics_api::set_max_angular_velocity(entity ent, physics_world& pw, float maxAVel)
	{
		max_velocity_change_cmd cmd;
		cmd.entity = ent;
		cmd.max_angular_velocity = maxAVel;

		pw.max_velocity_change_cmd_buffer.push_back(cmd);
	}

}
