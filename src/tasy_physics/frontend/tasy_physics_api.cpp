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

	void physics_api::destroy_physical_entity(ecs& ecs, entity entity, physics_engine& physics_engine)
	{
#ifdef _DEBUG
		// std::cout << "Destroying physical entity..." << std::endl;
#endif // _DEBUG

		if (ecs.has_component<tasy::physics_material>(entity)) {
			physics_engine.delete_material(entity);
			ecs.erase<tasy::physics_material>(entity);
#ifdef _DEBUG
			// std::cout << "Material component present? " << (ecs.has_component<tasy::physics_material>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		}

		remove_collider_from_entity(ecs, entity);
		remove_sensor_from_entity(ecs, entity);

		ecs.erase_ok<tasy::collision>(entity);
#ifdef _DEBUG
		// std::cout << "Collision component present? " << (ecs.has_component<tasy::collision>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG

		ecs.erase_ok<tasy::rigidbody_dynamic>(entity);
#ifdef _DEBUG
		// std::cout << "RBD component present? " << (ecs.has_component<tasy::rigidbody_dynamic>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::rigidbody_kinematic>(entity);
#ifdef _DEBUG
		// std::cout << "RBK component present? " << (ecs.has_component<tasy::rigidbody_kinematic>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::rigidbody_static>(entity);
#ifdef _DEBUG
		// std::cout << "RBS component present? " << (ecs.has_component<tasy::rigidbody_static>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG


		physics_engine.destroy_entity_actor(entity);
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

	void physics_api::remove_collider_from_entity(ecs& ecs, entity entity)
	{
		ecs.erase_ok<tasy::collider_box>(entity);
#ifdef _DEBUG
		// std::cout << "Box collider component present? " << (ecs.has_component<tasy::collider_box>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::collider_capsule>(entity);
#ifdef _DEBUG
		// std::cout << "Capsule collider component present? " << (ecs.has_component<tasy::collider_capsule>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::collider_sphere>(entity);
#ifdef _DEBUG
		// std::cout << "Sphere collider component present? " << (ecs.has_component<tasy::collider_sphere>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
	}

	void physics_api::remove_sensor_from_entity(ecs & ecs, entity entity)
	{
		ecs.erase_ok<tasy::sensor_box>(entity);
#ifdef _DEBUG
		// std::cout << "Box sensor component present? " << (ecs.has_component<tasy::sensor_box>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::sensor_capsule>(entity);
#ifdef _DEBUG
		// std::cout << "Capsule sensor component present? " << (ecs.has_component<tasy::sensor_capsule>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
		ecs.erase_ok<tasy::sensor_sphere>(entity);
#ifdef _DEBUG
		// std::cout << "Sphere sensor component present? " << (ecs.has_component<tasy::sensor_sphere>(entity) ? "Yes" : "No") << std::endl;
#endif // _DEBUG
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

}
