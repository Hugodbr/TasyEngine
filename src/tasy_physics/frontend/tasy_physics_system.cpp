#include "tasy_physics_system.hpp"

#include <iostream>
#include <algorithm>
#include <cmath>
#include <cassert>
#include <utility>
//#include <unordered_set>

#include <frontend/components/tasy_physics_colliders.hpp>
#include <frontend/tasy_physics_api.hpp>
#include <backend/types/tasy_physics_box_geometry.hpp>
#include <backend/types/tasy_physics_sphere_geometry.hpp>
#include <backend/types/tasy_physics_capsule_geometry.hpp>
#include <tasy_position.hpp>
#include <tasy_velocity.hpp>
#include <tasy_acceleration.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_aabb.hpp>
#include <tasy_error.hpp>
#include "frontend/components/tasy_physics_collision_data.hpp"
#include <hamilton/tasy_spatial.hpp>
#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>


namespace tasy 
{
	physics_system::physics_system()
	{

	}

	physics_system::~physics_system()
	{
		m_physics_engine = nullptr;
		m_initialized = false;
	}

	bool physics_system::init(physics_engine* physics_engine)
	{
		bool success = false;

		if (m_initialized) {
			std::cout << "Already initialized physics system" << std::endl;
		}
		else {
			m_physics_engine = physics_engine;
			m_initialized = true;
			success = true;
		}
		return success;
	}

	void physics_system::fixed_update(ecs& engine_ecs_system, physics_world &physical_world)
	{
		assert(m_physics_engine->has_scene() && "[physics_system::fixed_update] Physx world (scene) was never created!");
		//if (!m_physics_engine->has_scene())
		//	return;

		resolve_dirty_bodies(engine_ecs_system, physical_world);

		process_dirty_components(engine_ecs_system, physical_world);

		consume_commands(physical_world);

		resolve_dirty_materials(engine_ecs_system, physical_world);

		integrate_kinematic_bodies(engine_ecs_system);

#ifdef _DEBUG
		clear_debug_data(physical_world);
#endif //_DEBUG

		clear_collision_components(engine_ecs_system);
		
		step_simulation();

		add_collision_components_and_data(engine_ecs_system);

#ifdef _DEBUG
		fill_debug_buffer(physical_world);
#endif //_DEBUG

		sync_components(engine_ecs_system);
		
		clear_world_cmd_buffers(physical_world);
	}

	void physics_system::force_update(ecs& engine_ecs_system, physics_world& physical_world)
	{
		assert(m_physics_engine->has_scene() && "[physics_system::fixed_update] Physx world (scene) was never created!");
		if (!m_physics_engine->has_scene())
			return;

		resolve_dirty_bodies(engine_ecs_system, physical_world);

		process_dirty_components(engine_ecs_system, physical_world);

		consume_commands(physical_world);

		resolve_dirty_materials(engine_ecs_system, physical_world);

		// Force update SKIPS the commented methods:
		// 
		//integrate_kinematic_bodies(ecs & engine_ecs_system);
		//clear_debug_data(physical_world);
		//clear_collision_components(engine_ecs_system);
		//step_simulation();
		//add_collision_components_and_data(engine_ecs_system);
		//fill_debug_buffer(physical_world);
		//sync_components(engine_ecs_system);

		clear_world_cmd_buffers(physical_world);
	}

	// =======================================================================================================
	// METHODS
	// Big methods that are part of the system pipeline. Most of them call submethods that are specialized.
	// =======================================================================================================

	void physics_system::resolve_dirty_bodies(ecs& engine_ecs_system, physics_world& physical_world)
	{
		process_dirty_rigidbodies(engine_ecs_system, physical_world);
		consume_add_rigidbody_commands(physical_world);
	}

	void physics_system::process_dirty_components(ecs &engine_ecs_system, physics_world &physical_world)
    {
		// Each submethod processes a type of component
		process_dirty_position(engine_ecs_system, physical_world);
		process_dirty_orientation(engine_ecs_system, physical_world);
		process_dirty_velocities(engine_ecs_system, physical_world);
		process_dirty_accelerations(engine_ecs_system, physical_world);
		process_dirty_max_velocities(engine_ecs_system, physical_world);
		process_dirty_damping(engine_ecs_system, physical_world);
		//process_dirty_scale(engine_ecs_system, physical_world);
		process_dirty_colliders(engine_ecs_system, physical_world);
		process_dirty_sensors(engine_ecs_system, physical_world);
    }

    void physics_system::consume_commands(physics_world &physical_world)
    {
		//consume_add_collider_commands(physical_world);
		//consume_add_sensor_commands(physical_world);
		//consume_add_material_commands(physical_world); // after collider

		// consume commands that are not about adding a physics component, for example, adding a force
		consume_clear_forces_commands(physical_world);
		consume_clear_torques_commands(physical_world);
		consume_add_force_commands(physical_world);
		consume_add_torque_commands(physical_world);

		consume_position_change_commands(physical_world);
		consume_orientation_change_commands(physical_world);
		consume_velocity_change_commands(physical_world);
		consume_rotation_change_commands(physical_world);

		consume_mass_change_commands(physical_world);
		consume_damping_change_commands(physical_world);
		consume_max_velocity_change_commands(physical_world);

		consume_collider_change_commands(physical_world);
		consume_sensor_change_commands(physical_world);

		// Must be last
		consume_entity_change_commands(physical_world);
    }

	void physics_system::resolve_dirty_materials(ecs& engine_ecs_system, physics_world& physical_world)
	{
		process_dirty_materials(engine_ecs_system, physical_world);
		consume_material_change_commands(physical_world);
	}

	std::pair<vec3_f32, quaternion_f32> physics_system::get_next_kinematic_transform(entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_cmp)
	{
		assert(m_physics_engine->entity_has_actor(entity) && "[physics_system::get_next_kinematic_transform] Entity has no actor.");

		float dt_f = static_cast<float>(delta_time);

		// Linear -----------------------------------------------------
		//std::cout << "acc linear = " << acc.linear << std::endl;
		vel_cmp.linear += acc_cmp.linear * dt_f;
		vel_cmp.linear *= std::powf(rb_cmp.linear_damping_coef, dt_f);

		// Cap max linear velocity
		vel_cmp.linear = (almost_equal(vel_cmp.linear, vec3_f32::zero, 0.000001f) ? vec3_f32::zero : vel_cmp.linear.normalized()) * std::min(vel_cmp.linear.norm(), rb_cmp.max_linear_velocity);

		pos_cmp.pos += vel_cmp.linear * dt_f;

		//std::cout << "position = " << pos.pos << std::endl;
		//std::cout << "velocity = " << vel.linear << std::endl;
		//std::cout << "=========================================================" << std::endl;

		// Angular ----------------------------------------------------
		// in world space
		vel_cmp.angular_world += acc_cmp.angular_world * dt_f;
		vel_cmp.angular_world *= std::powf(rb_cmp.angular_damping_coef, dt_f);
		// local/body space
		vel_cmp.angular_body += acc_cmp.angular_body * dt_f;
		vel_cmp.angular_body *= std::powf(rb_cmp.angular_damping_coef, dt_f);

		versor_f32 q = versor_f32::from(ori_cmp.ori);
		// body angular velocity -> world angular velocity
		vec3_f32 angular_body_world = versor_rotate(q, vel_cmp.angular_body);

		// total angular velocity in world space
		vec3_f32 angular_total_world = vel_cmp.angular_world + angular_body_world;

		// Cap max angular velocity
		angular_total_world = almost_equal(angular_total_world, vec3_f32::zero, 0.001f) ? vec3_f32::zero : angular_total_world.normalized() * std::min(angular_total_world.norm(), rb_cmp.max_angular_velocity);

		// rotation from angular velocity
		quaternion_f32 dq = quaternion_from_angular_velocity(angular_total_world, dt_f);

		// integrate (world space angular velocity
		quaternion_f32 q_new = dq * q.into();

		// normalize
		ori_cmp.ori = q_new; // orientation in world space

		return { pos_cmp.pos, ori_cmp.ori };
	}

	void physics_system::integrate_kinematic_bodies(ecs& engine_ecs_system)
	{
		auto view = engine_ecs_system.iter<position&, velocity&, orientation&, acceleration&, rigidbody_kinematic>();

		//std::cout << "integrate_kinematic_bodies " << std::endl;

		double dt = m_physics_engine->get_fixed_update_time();

		for (auto [entity, pos, vel, ori, acc, rb] : view)
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[physics_system::integrate_kinematic_bodies] Entity has no actor.");

			// IF Entity was removed from the scene, skip
			if (!m_physics_engine->entity_actor_is_at_scene(entity))
				continue;
			//std::cout << "=========================================================" << std::endl;
			//std::cout << "position = " << pos.pos << std::endl;
			//std::cout << "velocity = " << vel.linear << std::endl;
			//std::cout << "--------------------------------------------------------" << std::endl;

			vec3_f32 previous_pos = pos.pos;
			(void)previous_pos;

			// Linear -----------------------------------------------------
			float dt_f = static_cast<float>(dt);
			//std::cout << "acc linear = " << acc.linear << std::endl;
			vel.linear += acc.linear * dt_f;
			vel.linear *= std::powf(rb.linear_damping_coef, dt_f);

			// Cap max linear velocity
			vel.linear = (almost_equal(vel.linear, vec3_f32::zero, 0.000001f) ? vec3_f32::zero : vel.linear.normalized()) * std::min(vel.linear.norm(), rb.max_linear_velocity);
			
			pos.pos += vel.linear * dt_f;

			//std::cout << "position = " << pos.pos << std::endl;
			//std::cout << "velocity = " << vel.linear << std::endl;
			//std::cout << "=========================================================" << std::endl;

			// Angular ----------------------------------------------------
			// in world space
			vel.angular_world += acc.angular_world * dt_f;
			vel.angular_world *= std::powf(rb.angular_damping_coef, dt_f);
			// local/body space
			vel.angular_body += acc.angular_body * dt_f;
			vel.angular_body *= std::powf(rb.angular_damping_coef, dt_f);

			versor_f32 q = versor_f32::from(ori.ori);
			// body angular velocity -> world angular velocity
			vec3_f32 angular_body_world = versor_rotate(q, vel.angular_body);

			// total angular velocity in world space
			vec3_f32 angular_total_world = vel.angular_world + angular_body_world;

			// Cap max angular velocity
			angular_total_world = almost_equal(angular_total_world, vec3_f32::zero, 0.001f) ? vec3_f32::zero : angular_total_world.normalized() * std::min(angular_total_world.norm(), rb.max_angular_velocity);
			
			// rotation from angular velocity
			quaternion_f32 dq = quaternion_from_angular_velocity(angular_total_world, dt_f);

			// integrate (world space angular velocity
			quaternion_f32 q_new = dq * q.into();

			// normalize
			ori.ori = q_new; // orientation in world space

			// Resets acceleration to zero. They are not conserved
			acc.linear = vec3_f32::zero;
			acc.angular_body = vec3_f32::zero;
			acc.angular_world = vec3_f32::zero;

			////std::cout << "getposPHYSX= " << m_physics_engine->get_position(entity).y() << std::endl;
			////std::cout << "getposCOMPO= " << pos.pos.y() << std::endl;
			// 
			//const auto& cb = engine_ecs_system.find<tasy::collider_box>(entity);

			//vec3_f32 pos_dx = { pos.pos.x() - previous_pos.x(), 0.0f, 0.0f };
			//vec3_f32 pos_dy = { 0.0f, pos.pos.y() - previous_pos.y(), 0.0f };
			//vec3_f32 pos_dz = { 0.0f, 0.0f, pos.pos.z() - previous_pos.z() };

			//vec3_f32 next_pos = previous_pos;

			//std::vector<tasy::entity> overlaps;
			//bool other_hit = false;

			////
			//std::unordered_set<tasy::entity> other_entities{};
			//// 
			//// X dir
			//overlaps.clear();
			//m_physics_engine->check_box_overlap_pose(pos_dx + previous_pos, ori.ori, cb.half_extends * 1.0f, overlaps);

			//for (auto e : overlaps) {
			//	// Con esto no te detectas a ti mismo
			//	if (e != entity && m_physics_engine->entity_rb_is_of_type(e, RigidBodyType::STATIC)) {
			//		//std::cout << "hit Entity: " << e << std::endl;
			//		other_hit = true;
			//		other_entities.insert(e);
			//	}
			//}

			//if (!other_hit)
			//	next_pos += pos_dx;

			//// Y dir
			//other_hit = false;
			//overlaps.clear();
			//m_physics_engine->check_box_overlap_pose(pos_dy + previous_pos, ori.ori, cb.half_extends * 1.0f, overlaps);

			//for (auto e : overlaps) {
			//	// Con esto no te detectas a ti mismo
			//	if (e != entity && m_physics_engine->entity_rb_is_of_type(e, RigidBodyType::STATIC)) {
			//		//std::cout << "hit Entity: " << e << std::endl;
			//		other_hit = true;
			//		other_entities.insert(e);
			//	}
			//}

			//if (!other_hit)
			//	next_pos += pos_dy;

			//// Z dir
			//other_hit = false;
			//overlaps.clear();
			//m_physics_engine->check_box_overlap_pose(pos_dz + previous_pos, ori.ori, cb.half_extends * 1.0f, overlaps);

			//for (auto e : overlaps) {
			//	// Con esto no te detectas a ti mismo
			//	if (e != entity && m_physics_engine->entity_rb_is_of_type(e, RigidBodyType::STATIC)) {
			//		//std::cout << "hit Entity: " << e << std::endl;
			//		other_hit = true;
			//		other_entities.insert(e);
			//	}
			//}

			////////
			//if (!other_hit)
			//	next_pos += pos_dz;

			//for (auto other_entity : other_entities) {
			//	//std::cout << "other e: " << e << std::endl;
			//	m_physics_engine->notifyContact_between_entities(entity, other_entity);
			//} 


			//m_physics_engine->set_kinematic_body_target(entity, next_pos, ori.ori);
			m_physics_engine->set_kinematic_body_target(entity, pos.pos, ori.ori);
			//pos.pos = next_pos;

		}

	}
#ifdef _DEBUG
    void physics_system::clear_debug_data(physics_world &physical_world)
    {
		physical_world.debug_data_buffer.debug_data_lines_buffer.clear();
    }
#endif // _DEBUG

    void physics_system::clear_collision_components(ecs &engine_ecs_system)
    {
		std::vector<entity> ent_to_erase = {};

		auto collisions = engine_ecs_system.iter<const collision&>();
		for (const auto& [entity, cls] : collisions) {
			ent_to_erase.push_back(entity);
		}

		for (auto& e : ent_to_erase) {
			// std::cout << "entity? " << e << std::endl;
			engine_ecs_system.erase<collision>(e);
			// if (!engine_ecs_system.has_component(ecs::COLLISION_ID, e))
			// 	std::cout << "cmp erased " << std::endl;
		}
    }

    void physics_system::step_simulation()
    {
		m_physics_engine->step_simulation();
    }

#ifdef _DEBUG
    void physics_system::fill_debug_buffer(physics_world &physical_world)
    {
		m_physics_engine->fill_debug_data(physical_world.debug_data_buffer);
    }
#endif

	void physics_system::add_collision_components_and_data(ecs& engine_ecs_system)
	{
		collision_report report = m_physics_engine->get_collision_report();

		for (const auto& data : report.data) 
		{
			entity a_entity = data.this_entity;

			// std::cout << "------------" << std::endl;
			// std::cout << "this: " << data.this_entity << std::endl;
			// std::cout << "other: " << data.other_entity << std::endl;
			// std::cout << "------------" << std::endl;

			if (!engine_ecs_system.has_component<collision>(a_entity)) {
				tasy::collision coll = make_collision_default();
				engine_ecs_system.add_component<collision>(a_entity, coll);
			}

			auto a_collision = engine_ecs_system.find_ok<collision>(a_entity);
			auto& collision_cmp = a_collision.value().get();
			if (collision_cmp.data.size() < collision_cmp.data.capacity())
				collision_cmp.data.push(data);
#ifdef _DEBUG
			else
				std::cout << "[physics_system::add_collision_components_and_data] collision::MAX_CAPACITY not suficient. Consider enlarging it." << std::endl;
#endif 
		}

		// TEST
		//if (report.data.size() > 0) {
		//	entity a_entity = report.data[0].this_entity;
		//	std::cout << a_entity << std::endl;
		//	std::cout << report.data[0].contact_type << std::endl;
		//auto a_collision = engine_ecs_system.find_ok<collision>(ecs::COLLISION_DATA_ID, a_entity);
		//std::cout << a_collision.value().get().data->other_entity << std::endl;
	}

    void physics_system::sync_components(ecs &engine_ecs_system)
    {
		auto view = engine_ecs_system.iter<position&, velocity&, orientation&>(
			);

		//std::cout << "sync " << std::endl;

		for (auto [entity, pos, vel, ori] : view) 
		{
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				// if NOT static, because physx wont move static anyway
				// BUT physics will resolve kinematic bodies collisions, which means their resolution should be brought to the component data orientation and position
				if (!m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::STATIC))
				{
					pos.pos = m_physics_engine->get_position(entity);
					ori.ori = m_physics_engine->get_orientation(entity);

					if (m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::DYNAMIC))
					{
						vel.linear = m_physics_engine->get_velocity(entity);
						vel.angular_world = m_physics_engine->get_rotation(entity);

						// Angular velocity (rotation) in body/local space are not used by dynamic bodies
						vel.angular_body = vec3_f32::zero;
					}
					//std::cout << "getposPHYSX= " << m_physics_engine->get_position(entity).y() << std::endl;
					//std::cout << "getposCOMPO= " << pos.pos.y() << std::endl;
				}

			}
		}
    }

    void physics_system::clear_world_cmd_buffers(physics_world &physical_world)
    {
		//physical_world.add_collider_cmd_buffer.clear();
		//physical_world.add_sensor_cmd_buffer.clear();
		physical_world.add_rb_static_cmd_buffer.clear();
		physical_world.add_rb_dynamic_cmd_buffer.clear();
		physical_world.add_rb_kinematic_cmd_buffer.clear();
		//physical_world.add_material_cmd_buffer.clear();

		physical_world.position_change_cmd_buffer.clear();
		physical_world.orientation_change_cmd_buffer.clear();
		physical_world.velocity_change_cmd_buffer.clear();
		physical_world.acceleration_change_cmd_buffer.clear();
		physical_world.rotation_world_change_cmd_buffer.clear();
		physical_world.acc_rotation_world_change_cmd_buffer.clear();
		//physical_world.scale_change_cmd_buffer.clear();
		physical_world.collider_change_cmd_buffer.clear();
		physical_world.sensor_change_cmd_buffer.clear();
		physical_world.mass_change_cmd_buffer.clear();
		physical_world.damping_change_cmd_buffer.clear();
		physical_world.max_velocity_change_cmd_buffer.clear();
		physical_world.material_change_cmd_buffer.clear();

		physical_world.add_force_cmd_buffer.clear();
		physical_world.add_torque_cmd_buffer.clear();
		physical_world.clear_force_cmd_buffer.clear();
		physical_world.clear_torque_cmd_buffer.clear();
		physical_world.entity_change_cmd_buffer.clear();
		// clear all wold command buffers. All was processed but physics system at this point for this frame
    }

	// =======================================================================================================
	// SUBMETHODS
	// =======================================================================================================

	void physics_system::process_dirty_rigidbodies(ecs& engine_ecs_system, physics_world& physical_world)
	{
		for (auto [entity, rb_kin] : engine_ecs_system.iter<rigidbody_kinematic>()) {
			if (!m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor NO representation in physx
			{
				assert(engine_ecs_system.has_component<velocity>(entity) 
					&& engine_ecs_system.has_component<acceleration>(entity)
					&& engine_ecs_system.has_component<scale>(entity)
					&& engine_ecs_system.has_component<orientation>(entity)
					&& engine_ecs_system.has_component<position>(entity)
					&& "[process_dirty_rigidbodies] Physical entities should have velocity and acceleration components. Use engine::create_entity_with_motion()");

				add_rb_kinematic_cmd cmd;
				cmd.entity = entity;
				physical_world.add_rb_kinematic_cmd_buffer.push_back(cmd);
			}
		}
		for (auto [entity, rb_dyn] : engine_ecs_system.iter<rigidbody_dynamic>()) {
			if (!m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor NO representation in physx
			{
				assert(engine_ecs_system.has_component<velocity>(entity) 
					&& engine_ecs_system.has_component<acceleration>(entity)
					&& engine_ecs_system.has_component<scale>(entity)
					&& engine_ecs_system.has_component<orientation>(entity)
					&& engine_ecs_system.has_component<position>(entity)
					&& "[process_dirty_rigidbodies] Physical entities should have velocity and acceleration components. Use engine::create_entity_with_motion()");

				add_rb_dynamic_cmd cmd;
				cmd.entity = entity;
				physical_world.add_rb_dynamic_cmd_buffer.push_back(cmd);
			}
		}
		for (auto [entity, rb_static] : engine_ecs_system.iter<rigidbody_static>()) {
			if (!m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor NO representation in physx
			{
				assert(!engine_ecs_system.has_component<velocity>(entity) 
					&& !engine_ecs_system.has_component<acceleration>(entity)
					&& engine_ecs_system.has_component<scale>(entity)
					&& engine_ecs_system.has_component<orientation>(entity)
					&& engine_ecs_system.has_component<position>(entity)
					&& "[process_dirty_rigidbodies] Physical entities should have velocity and acceleration components. Use engine::create_entity_with_motion()");

				add_rb_static_cmd cmd;
				cmd.entity = entity;
				physical_world.add_rb_static_cmd_buffer.push_back(cmd);
			}
		}
	}

	void physics_system::consume_add_rigidbody_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.add_rb_static_cmd_buffer) {
			m_physics_engine->create_rigid_static(cmd.entity);

			entity_change_cmd cmd2;
			cmd2.entity = cmd.entity;
			cmd2.action = EntityChangeType::ADD;
			physical_world.entity_change_cmd_buffer.push_back(cmd2);
		}

		for (auto& cmd : physical_world.add_rb_dynamic_cmd_buffer) {
			m_physics_engine->create_rigid_dynamic(cmd.entity);

			entity_change_cmd cmd2;
			cmd2.entity = cmd.entity;
			cmd2.action = EntityChangeType::ADD;
			physical_world.entity_change_cmd_buffer.push_back(cmd2);
		}

		for (auto& cmd : physical_world.add_rb_kinematic_cmd_buffer) {
			m_physics_engine->create_rigid_kinematic(cmd.entity);

			entity_change_cmd cmd2;
			cmd2.entity = cmd.entity;
			cmd2.action = EntityChangeType::ADD;
			physical_world.entity_change_cmd_buffer.push_back(cmd2);
		}
	}

	// =================================================================================================
	// Consume commands about adding components
 //   void physics_system::consume_add_collider_commands(physics_world &physical_world)
 //   {
	//	for (auto& cmd : physical_world.add_collider_cmd_buffer) {

	//		switch (cmd.type) 
	//		{
	//		case geometry_type::BOX:
	//		{
	//			box_geometry bxg = box_geometry(cmd.cb.half_extends);
	//			if (!bxg.is_valid())
	//				std::cerr << "[physics_system::consume_add_collider_commands] Box geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, bxg, false);
	//			break;
	//		}
	//		case geometry_type::SPHERE:
	//		{
	//			sphere_geometry spg = sphere_geometry(cmd.cs.radius);
	//			if (!spg.is_valid())
	//				std::cerr << "[physics_system::consume_add_collider_commands] Sphere geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, spg, false);
	//			break;
	//		}
	//		case geometry_type::CAPSULE:
	//		{
	//			capsule_geometry cpg = capsule_geometry(cmd.cc.radius, cmd.cc.half_height);
	//			if (!cpg.is_valid())
	//				std::cerr << "[physics_system::consume_add_collider_commands] Capsule geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, cpg, false);
	//			break;
	//		}
	//		default:
	//			tasy::debugbreak_unreachable("fatal error: invalid geometry type in add_collider_cmd_buffer");
	//		}
	//	}

 //   }

	//void physics_system::consume_add_sensor_commands(physics_world& physical_world)
	//{
	//	for (auto& cmd : physical_world.add_sensor_cmd_buffer) {

	//		switch (cmd.type)
	//		{
	//		case geometry_type::BOX:
	//		{
	//			box_geometry bxg = box_geometry(cmd.sb.half_extends);
	//			if (!bxg.is_valid())
	//				std::cerr << "[physics_system::consume_add_sensor_commands] Box geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, bxg, true);
	//			break;
	//		}
	//		case geometry_type::SPHERE:
	//		{
	//			sphere_geometry spg = sphere_geometry(cmd.ss.radius);
	//			if (!spg.is_valid())
	//				std::cerr << "[physics_system::consume_add_sensor_commands] Sphere geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, spg, true);
	//			break;
	//		}
	//		case geometry_type::CAPSULE:
	//		{
	//			capsule_geometry cpg = capsule_geometry(cmd.sc.radius, cmd.sc.half_height);
	//			if (!cpg.is_valid())
	//				std::cerr << "[physics_system::consume_add_sensor_commands] Capsule geometry not valid!" << std::endl;
	//			m_physics_engine->attach_shape(cmd.entity, cpg, true);
	//			break;
	//		}
	//		default:
	//			tasy::unimplemented_fail("consume_add_sensor_commands: only BOX, SPHERE and CAPSULE sensors are supported for now");
	//		}
	//	}
	//}



	//void physics_system::consume_add_material_commands(physics_world& physical_world)
	//{
	//	for (auto& cmd : physical_world.add_material_cmd_buffer) {
	//		material_change_cmd cmd2(cmd.entity, cmd.pm.static_friction, cmd.pm.dynamic_friction, cmd.pm.restitution);
	//		physical_world.material_change_cmd_buffer.push_back(cmd2);
	//	}
	//}

	// =================================================================================================
	// Process dirty components to produce commands

    void physics_system::process_dirty_position(ecs &engine_ecs_system, physics_world &physical_world)
    {
		auto positions = engine_ecs_system.iter<position>();
		for (auto [entity, pos] : positions) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				// if NOT kinematic:
				// Kinematic bodies are always dirty.
				// User may change the position of a static body initially, but shouldn't keep doing it.
				//if (!m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::KINEMATIC)) {
					vec3_f32 pos_physics = m_physics_engine->get_position(entity);
					// Checks if the position is almost the same, if it's NOT then the command is produced
					if (!almost_equal(pos_physics, pos.pos, tolerance)) {
						physical_world.position_change_cmd_buffer.push_back({ entity, pos.pos });
					}					
				//}
			}
		}
    }

	void physics_system::process_dirty_orientation(ecs& engine_ecs_system, physics_world& physical_world)
	{
		auto orientations = engine_ecs_system.iter<orientation>();
		for (auto [entity, ori] : orientations) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				// if NOT kinematic:
				// Kinematic bodies are always dirty.
				// User may change the orientation of a static body initially, but shouldn't keep doing it.
				//if (!m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::KINEMATIC)) {
					quaternion_f32 ori_physics = m_physics_engine->get_orientation(entity);
					// Checks if the orientation is almost the same, if it's NOT then the command is produced
					if (!almost_equal(ori_physics, ori.ori, tolerance)) {
						physical_world.orientation_change_cmd_buffer.push_back({ entity, ori.ori });
					//}
				}
			}
		}
	}

	void physics_system::process_dirty_materials(ecs& engine_ecs_system, physics_world& physical_world)
	{
		auto materials = engine_ecs_system.iter<physics_material>();
		for (auto [entity, material] : materials) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				bool has_changed = false;

				float sf = m_physics_engine->get_material_static_friction(entity);
				float df = m_physics_engine->get_material_dynamic_friction(entity);
				float r = m_physics_engine->get_material_restitution(entity);

				material_change_cmd cmd(entity, sf, df, r);

				if (!almost_equal(material.static_friction, sf, tolerance)) {
#ifdef _DEBUG 
					//std::cout << "material ss cmp : " << material.static_friction << std::endl;
					//std::cout << "physx ss cmp : " << sf << std::endl;
#endif // _DEBUG
					has_changed = true;
					cmd.static_friction = material.static_friction;
				}
				if (!almost_equal(material.dynamic_friction, df, tolerance)) {
#ifdef _DEBUG 
					//std::cout << "material df cmp : " << material.dynamic_friction << std::endl;
					//std::cout << "physx df cmp : " << df << std::endl;
#endif // _DEBUG
					has_changed = true;
					cmd.dynamic_friction = material.dynamic_friction;
				}
				if (!almost_equal(material.restitution, r, tolerance)) {
#ifdef _DEBUG 
					//std::cout << "material r cmp : " << material.restitution << std::endl;
					//std::cout << "physx r cmp : " << r << std::endl;
#endif // _DEBUG
					has_changed = true;
					cmd.restitution = material.restitution;
				}

				if (has_changed) {
#ifdef _DEBUG
					//std::cout << "material has changed for entity: " << entity << std::endl;
#endif // _DEBUG
					physical_world.material_change_cmd_buffer.push_back(cmd);
				}
			}
		}
	}

	void physics_system::process_dirty_max_velocities(ecs& engine_ecs_system, physics_world& physical_world)
	{
		auto rb_dynamic = engine_ecs_system.iter<rigidbody_dynamic>();
		for (auto [entity, rbdyn] : rb_dynamic) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				const float max_vel_physics = m_physics_engine->get_max_velocity(entity);
				const float max_rot_physics = m_physics_engine->get_max_rotation(entity);
				const float max_vel_cmp = rbdyn.max_linear_velocity;
				const float max_rot_cmp = rbdyn.max_angular_velocity;

				//std::cout << "max vel physxs? " << max_vel_physics << std::endl;
				//std::cout << "max vel cmp? " << max_vel_cmp << std::endl;

				max_velocity_change_cmd cmd;
				cmd.entity = entity;
				cmd.max_linear_velocity = max_vel_cmp;
				cmd.max_angular_velocity = max_rot_physics;

				bool change = !almost_equal(max_vel_physics, max_vel_cmp, tolerance) || !almost_equal(max_rot_physics, max_rot_cmp, tolerance);

				if (change)
					physical_world.max_velocity_change_cmd_buffer.push_back(cmd);
			}
		}

		// KINEMATICS ARE PROCESSED IN INTEGRATE METHOD
		// 
	}

	void physics_system::process_dirty_damping(ecs& engine_ecs_system, physics_world& physical_world)
	{
		auto rb_dynamic = engine_ecs_system.iter<rigidbody_dynamic>();
		for (auto [entity, rbdyn] : rb_dynamic) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				const float linear_damping_physics = m_physics_engine->get_linear_damping(entity);
				const float angular_damping_physics = m_physics_engine->get_angular_damping(entity);
				const float damping_vel_cmp = rbdyn.linear_damping_coef;
				const float damping_rot_cmp = rbdyn.angular_damping_coef;

				damping_change_cmd cmd;
				cmd.entity = entity;
				cmd.linear = damping_vel_cmp;
				cmd.angular = damping_rot_cmp;

				bool change = false;

				if (!almost_equal(linear_damping_physics, damping_vel_cmp, tolerance)) {
					cmd.linear = damping_vel_cmp;
					change = true;
				}

				if (!almost_equal(angular_damping_physics, damping_rot_cmp, tolerance)) {
					cmd.angular = damping_rot_cmp;
					change = true;
				}

				if (change)
					physical_world.damping_change_cmd_buffer.push_back(cmd);
			}
		}

		// KINEMATICS ARE PROCESSED IN INTEGRATE METHOD
		// 
	}

    void physics_system::process_dirty_velocities(ecs &engine_ecs_system, physics_world &physical_world)
    {
		auto velocities = engine_ecs_system.iter<velocity>();
		for (auto [entity, vel] : velocities) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				// if DYNAMIC, user could want to change velocity manually, ignoring simulation
				if (m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::DYNAMIC)) 
				{
					vec3_f32 vel_physics = m_physics_engine->get_velocity(entity);
					// Checks if the velocity linear is almost the same, if it's NOT then the command is produced
					if (!almost_equal(vel_physics, vel.linear, tolerance)) {
#ifdef _DEBUG
						//std::cout << "[physics_system::process_dirty_velocities] A Dynamic body velocity marked as dirty is about to be set. The physics engine might ignore forces acting on this body by doing that. Prefer add_force with force_mode::VELOCITY if the intent is to keep a real simulation." << std::endl;
#endif // _DEBUG
						physical_world.velocity_change_cmd_buffer.push_back({ entity, vel.linear });
					}

					vec3_f32 rot_physics = m_physics_engine->get_rotation(entity);
					// Checks if the velocity angular is almost the same, if it's NOT then the command is produced
					if (!almost_equal(rot_physics, vel.angular_world, tolerance)) {
#ifdef _DEBUG
						//std::cout << "[physics_system::process_dirty_velocities] A Dynamic body rotation marked as dirty is about to be set. The physics engine might ignore forces acting on this body by doing that. Prefer add_force with force_mode::VELOCITY if the intent is to keep a real simulation." << std::endl;
#endif // _DEBUG
						physical_world.rotation_world_change_cmd_buffer.push_back({ entity, vel.angular_world });
					}
#ifdef _DEBUG
					if (!almost_equal(vec3_f32::zero, vel.angular_body, tolerance)) {
						//std::cout << "[physics_system::process_dirty_velocities] A Dynamic body rotation marked as dirty for BODY SPACE, but DYNAMIC bodies ignore body/local space values. You should perform the desired rotation in world space." << std::endl;
					}
#endif // _DEBUG
				}

				// KINEMATICS ARE PROCESSED IN INTEGRATE METHOD
				// 
				//else if (m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::KINEMATIC)) 
				//{
				//	physical_world.velocity_change_cmd_buffer.push_back({ entity, vel.linear });
				//	physical_world.rotation_world_change_cmd_buffer.push_back({ entity, vel.angular_world });
				//	physical_world.rotation_body_change_cmd_buffer.push_back({ entity, vel.angular_body });
				//}
			}
		}
    }

    void physics_system::process_dirty_accelerations(ecs &engine_ecs_system, physics_world &physical_world)
    {
		auto accelerations = engine_ecs_system.iter<acceleration>();
		for (auto [entity, acc] : accelerations) {
			if (m_physics_engine->entity_has_actor(entity)) // checks only for entities that have actor representation in physx
			{
				// if DYNAMIC, user could want to change acceleration manually, ignoring simulation
				if (m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::DYNAMIC))
				{
					vec3_f32 acc_physics = m_physics_engine->get_acceleration(entity);
					// Checks if the acceleration linear is almost the same, if it's NOT then the command is produced
					if (!almost_equal(acc_physics, acc.linear, tolerance)) {
#ifdef _DEBUG
						std::cout << "[physics_system::process_dirty_acceleration] A Dynamic body acceleration marked as dirty is about to be set. The physics engine will CLEAR forces of type FORCE and ACCELERATION. Prefer add_force with force_mode::ACCELERATION if the intent is to keep a real simulation." << std::endl;
#endif // _DEBUG
						physics_api::clear_forces_of_type(entity, physical_world, force_mode_type::FORCE_ACCELERATION);
						physical_world.acceleration_change_cmd_buffer.push_back({ entity, acc.linear });
					}

					vec3_f32 acc_rot_physics = m_physics_engine->get_angular_acceleration(entity);
					// Checks if the acceleration angular is almost the same, if it's NOT then the command is produced
					if (!almost_equal(acc_rot_physics, acc.angular_world, tolerance)) {
#ifdef _DEBUG
						std::cout << "[physics_system::process_dirty_acceleration] A Dynamic body rotation acceleration marked as dirty is about to be set.  The physics engine will CLEAR torques of type FORCE and ACCELERATION. Prefer add_torque with force_mode::ACCELERATION if the intent is to keep a real simulation." << std::endl;
#endif // _DEBUG
						physics_api::clear_torques_of_type(entity, physical_world, force_mode_type::FORCE_ACCELERATION);
						physical_world.acc_rotation_world_change_cmd_buffer.push_back({ entity, acc.angular_world });
						// For dynamic bodies the acc rotation in body/local space is read-only so we set to zero
						//physical_world.acc_rotation_body_change_cmd_buffer.push_back({ entity, vec3_f32::zero });
					}
#ifdef _DEBUG
					if (!almost_equal(vec3_f32::zero, acc.angular_body, tolerance)) {
						std::cout << "[physics_system::process_dirty_acceleration] A Dynamic body rotation acceleration marked as dirty for BODY SPACE, but DYNAMIC bodies ignore body/local space values. You should perform the desired rotation in world space." << std::endl;
					}
#endif // _DEBUG
				}

				// KINEMATICS ARE PROCESSED IN INTEGRATE METHOD
				// 
				//// For kinematic bodies component data is KING, physx only follows
				//else if (m_physics_engine->entity_rb_is_of_type(entity, RigidBodyType::KINEMATIC))
				//{
				//	physical_world.acceleration_change_cmd_buffer.push_back({ entity, acc.linear });
				//	physical_world.acc_rotation_world_change_cmd_buffer.push_back({ entity, acc.angular_world });
				//	physical_world.acc_rotation_body_change_cmd_buffer.push_back({ entity, acc.angular_body });
				//}
			}
		}
    }

  //  void physics_system::process_dirty_scale(ecs &engine_ecs_system, physics_world &physical_world)
  //  {
		//auto scales = engine_ecs_system.iter<scale>();
		//for (auto [entity, scl] : scales) {
		//	physical_world.scale_change_cmd_buffer.push_back({ entity,scl.scale });
		//}
  //  }

	void physics_system::process_dirty_colliders(ecs& engine_ecs_system, physics_world& physical_world)
	{
		// BOX
		for (auto [entity, col] : engine_ecs_system.iter<tasy::collider_box&>())
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_colliders] Entity has no actor.");

			if (m_physics_engine->entity_has_collision_shape(entity)) {
				tasy::collider_box cb = m_physics_engine->get_box_collider_dim(entity);
				if (!almost_equal(cb.half_extends, col.half_extends, tolerance)) {
					//std::cout << "[process_dirty_colliders] not almost equal. Phsyx=" << cb.half_extends << " . Component=" << col.half_extends << std::endl;
					collider_change_cmd cmd(entity, geometry_type::BOX, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<collider_autofit>(entity)) {
					engine_ecs_system.erase<collider_autofit>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_colliders] Trying to autofit a collider but the entity has no AABB component.");
					
					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>(entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);
					vec3_f32 half_extents = aabb_cmp.box * scale_cmp.scale / 2.0f;

					collider_box cb_cmp = make_collider_box(half_extents);
					col = cb_cmp;
					collider_change_cmd cmd(entity, cb_cmp.type, cb_cmp);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
				else {
					collider_change_cmd cmd(entity, col.type, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
		}

		// SPHERE
		for (auto [entity, col] : engine_ecs_system.iter<tasy::collider_sphere&>()) 
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_colliders] Entity has no actor.");

			if (m_physics_engine->entity_has_collision_shape(entity)) {
				tasy::collider_sphere cs = m_physics_engine->get_sphere_collider_dim(entity);
				if (!almost_equal(cs.radius, col.radius, tolerance)) {
					collider_change_cmd cmd(entity, geometry_type::SPHERE, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<collider_autofit>(entity)) {
					engine_ecs_system.erase<collider_autofit>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_colliders] Trying to autofit a collider but the entity has no AABB component.");

					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>(entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);

					// Sphere takes height as reference to radius
					float radius = aabb_cmp.box.y() * scale_cmp.scale.y() / 2.0f;

					collider_sphere cs_cmp = make_collider_sphere(radius);
					col = cs_cmp;
					collider_change_cmd cmd(entity, cs_cmp.type, cs_cmp);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
				else {
					collider_change_cmd cmd(entity, col.type, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
		}

		// CAPSULE
		for (auto [entity, col] : engine_ecs_system.iter<tasy::collider_capsule&>()) 
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_colliders] Entity has no actor.");

			if (m_physics_engine->entity_has_collision_shape(entity)) {
				tasy::collider_capsule cc = m_physics_engine->get_capsule_collider_dim(entity);
				if (!almost_equal(cc.radius, col.radius, tolerance) || !almost_equal(cc.half_height, col.half_height, tolerance)) {
					collider_change_cmd cmd(entity, geometry_type::CAPSULE, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<collider_autofit>(entity)) {
					engine_ecs_system.erase<collider_autofit>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_colliders] Trying to autofit a collider but the entity has no AABB component.");

					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>( entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);

					vec3_f32 real_size = aabb_cmp.box * scale_cmp.scale;
					float radius = std::max(real_size.x() / 2.0f, real_size.z() / 2.0f);
					float half_height = real_size.y() - 2 * radius;

					collider_capsule cc_cmp = make_collider_capsule(radius, half_height);
					col = cc_cmp;
					collider_change_cmd cmd(entity, cc_cmp.type, cc_cmp);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
				else {
					collider_change_cmd cmd(entity, col.type, col);
					physical_world.collider_change_cmd_buffer.push_back(cmd);
				}
			}
		}
	}

	void physics_system::process_dirty_sensors(ecs& engine_ecs_system, physics_world& physical_world)
	{

		// BOX
		for (auto [entity, sen] : engine_ecs_system.iter<tasy::sensor_box&>()) 
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_sensors] Entity has no actor.");

			if (m_physics_engine->entity_has_trigger_shape(entity)) {
				tasy::sensor_box cb = m_physics_engine->get_box_sensor_dim(entity);
				if (!almost_equal(cb.half_extends, sen.half_extends, tolerance)) {
					sensor_change_cmd cmd(entity, geometry_type::BOX, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<sensor_fit_with_offset>(entity)) {
					const auto& sensor_fit_cmp = engine_ecs_system.find<tasy::sensor_fit_with_offset>(entity);
					float offset = sensor_fit_cmp.offset;
					engine_ecs_system.erase<sensor_fit_with_offset>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_colliders] Trying to autofit a collider but the entity has no AABB component.");

					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>(entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);
					vec3_f32 half_extents = aabb_cmp.box * scale_cmp.scale / 2.0f;

					sensor_box cb_cmp = make_sensor_box(half_extents, offset);
					sen = cb_cmp;
					sensor_change_cmd cmd(entity, cb_cmp.type, cb_cmp);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
				else {
					sensor_change_cmd cmd(entity, sen.type, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
		}

		// SPHERE
		for (auto [entity, sen] : engine_ecs_system.iter<tasy::sensor_sphere&>())
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_sensors] Entity has no actor.");

			if (m_physics_engine->entity_has_trigger_shape(entity)) {
				tasy::sensor_sphere cs = m_physics_engine->get_sphere_sensor_dim(entity);
				if (!almost_equal(cs.radius, sen.radius, tolerance)) {
					sensor_change_cmd cmd(entity, geometry_type::SPHERE, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<sensor_fit_with_offset>(entity)) {
					const auto& sensor_fit_cmp = engine_ecs_system.find<tasy::sensor_fit_with_offset>(entity);
					float offset = sensor_fit_cmp.offset;
					engine_ecs_system.erase<sensor_fit_with_offset>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_sensors] Trying to autofit a collider but the entity has no AABB component.");

					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>(entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);

					// Sphere takes height as reference to radius
					float radius = aabb_cmp.box.y() * scale_cmp.scale.y() / 2.0f;

					sensor_sphere cs_cmp = make_sensor_sphere(radius, offset);
					sen = cs_cmp;
					sensor_change_cmd cmd(entity, cs_cmp.type, cs_cmp);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
				else {
					sensor_change_cmd cmd(entity, sen.type, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
		}

		// CAPSULE
		for (auto [entity, sen] : engine_ecs_system.iter<tasy::sensor_capsule&>())
		{
			assert(m_physics_engine->entity_has_actor(entity) && "[process_dirty_sensors] Entity has no actor.");

			if (m_physics_engine->entity_has_trigger_shape(entity)) {
				tasy::sensor_capsule cc = m_physics_engine->get_capsule_sensor_dim(entity);
				if (!almost_equal(cc.radius, sen.radius, tolerance) || !almost_equal(cc.half_height, sen.half_height, tolerance)) {
					sensor_change_cmd cmd(entity, geometry_type::CAPSULE, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
			else {
				// autofit
				if (engine_ecs_system.has_component<sensor_fit_with_offset>(entity)) {
					const auto& sensor_fit_cmp = engine_ecs_system.find<tasy::sensor_fit_with_offset>(entity);
					float offset = sensor_fit_cmp.offset;
					engine_ecs_system.erase<sensor_fit_with_offset>(entity);

					assert(engine_ecs_system.has_component<aabb>(entity) && "[physics_system::process_dirty_sensors] Trying to autofit a collider but the entity has no AABB component.");

					const auto& scale_cmp = engine_ecs_system.find<tasy::scale>(entity);
					const auto& aabb_cmp = engine_ecs_system.find<tasy::aabb>(entity);

					vec3_f32 real_size = aabb_cmp.box * scale_cmp.scale;
					float radius = std::max(real_size.x() / 2.0f, real_size.z() / 2.0f);
					float half_height = real_size.y() - 2 * radius;

					sensor_capsule sc_cmp = make_sensor_capsule(radius, half_height, offset);
					sen = sc_cmp;
					sensor_change_cmd cmd(entity, sc_cmp.type, sc_cmp);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
				else {
					sensor_change_cmd cmd(entity, sen.type, sen);
					physical_world.sensor_change_cmd_buffer.push_back(cmd);
				}
			}
		}
	}

	// =================================================================================================
	// Consume commands

	void physics_system::consume_clear_forces_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.clear_force_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC)
				&& "[physics_system::consume_clear_forces_commands] Only valid for dynamic. Sorry, I don't make the rules.");

			switch (cmd.f_m)
			{
			case force_mode_type::ALL:
				m_physics_engine->clear_forces(cmd.entity, force_mode::FORCE);
				m_physics_engine->clear_forces(cmd.entity, force_mode::IMPULSE);
				break;
			case force_mode_type::FORCE_ACCELERATION:
				m_physics_engine->clear_forces(cmd.entity, force_mode::FORCE);
				break;
			case force_mode_type::IMPULSE_VELOCITY:
				m_physics_engine->clear_forces(cmd.entity, force_mode::IMPULSE);
				break;
			}
		}
	}

	void physics_system::consume_clear_torques_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.clear_torque_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC)
				&& "[physics_system::consume_clear_torques_commands] Only valid for dynamic. Sorry, I don't make the rules.");

			switch (cmd.f_m)
			{
			case force_mode_type::ALL:
				m_physics_engine->clear_torques(cmd.entity, force_mode::FORCE);
				m_physics_engine->clear_torques(cmd.entity, force_mode::IMPULSE);
				break;
			case force_mode_type::FORCE_ACCELERATION:
				m_physics_engine->clear_torques(cmd.entity, force_mode::FORCE);
				break;
			case force_mode_type::IMPULSE_VELOCITY:
				m_physics_engine->clear_torques(cmd.entity, force_mode::IMPULSE);
				break;
			}
		}
	}

	void physics_system::consume_add_force_commands(physics_world &physical_world)
    {
		for (auto& cmd : physical_world.add_force_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC)
				&& "[physics_system::consume_add_force_commands] Only valid for dynamic. Sorry, I don't make the rules.");

			m_physics_engine->add_force(cmd.entity, cmd.force, cmd.f_m);
		}
    }

	void physics_system::consume_add_torque_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.add_torque_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC)
				&& "[physics_system::consume_add_force_commands] Only valid for dynamic. Sorry, I don't make the rules.");

			m_physics_engine->add_torque(cmd.entity, cmd.torque, cmd.f_m);
		}
	}
	
    void physics_system::consume_position_change_commands(physics_world &physical_world)
    {
		for (auto& cmd : physical_world.position_change_cmd_buffer) {
			m_physics_engine->set_position(cmd.entity, cmd.pos);
		}
    }

	void physics_system::consume_orientation_change_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.orientation_change_cmd_buffer) {
			m_physics_engine->set_orientation(cmd.entity, cmd.ori);
		}
	}

    void physics_system::consume_velocity_change_commands(physics_world &physical_world)
    {
		for (auto& cmd : physical_world.velocity_change_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC) && "[physics_system::consume_velocity_change_commands] Only valid for dynamic bodies. Something is wrong.");

			m_physics_engine->set_velocity(cmd.entity, cmd.vel);
		}
    }

	void physics_system::consume_rotation_change_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.rotation_world_change_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC) && "[physics_system::consume_rotation_change_commands] Only valid for dynamic bodies. Something is wrong.");

			m_physics_engine->set_rotation(cmd.entity, cmd.rot_world);
		}
	}

	void physics_system::consume_acceleration_change_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.acceleration_change_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC) && "[physics_system::consume_acceleration_change_commands] Only valid for dynamic bodies. Something is wrong.");

			m_physics_engine->set_velocity(cmd.entity, cmd.acc);
		}
	}

	void physics_system::consume_acceleration_rotation_change_commands(physics_world& physical_world)
	{
		for (auto& cmd : physical_world.acc_rotation_world_change_cmd_buffer) {
			assert(m_physics_engine->entity_rb_is_of_type(cmd.entity, RigidBodyType::DYNAMIC) && "[physics_system::consume_acceleration_rotation_change_commands] Only valid for dynamic bodies. Something is wrong.");

			m_physics_engine->set_velocity(cmd.entity, cmd.acc_rot_world);
		}
	}

	void physics_system::consume_mass_change_commands(physics_world& pw)
	{
		for (auto& cmd : pw.mass_change_cmd_buffer) {
			m_physics_engine->set_mass(cmd.entity, cmd.mass);
		}
	}

	void physics_system::consume_damping_change_commands(physics_world& pw)
	{
		for (auto& cmd : pw.damping_change_cmd_buffer) {
			m_physics_engine->set_linear_damping(cmd.entity, cmd.linear);
			m_physics_engine->set_angular_damping(cmd.entity, cmd.angular);
		}
	}

	void physics_system::consume_max_velocity_change_commands(physics_world& pw)
	{
		for (auto& cmd : pw.max_velocity_change_cmd_buffer) {
			if (cmd.max_linear_velocity >= 0.0f)
				m_physics_engine->set_max_linear_velocity(cmd.entity, cmd.max_linear_velocity);
			if (cmd.max_angular_velocity >= 0.0f)
				m_physics_engine->set_max_angular_velocity(cmd.entity, cmd.max_angular_velocity);
		}
	}

	void physics_system::consume_material_change_commands(physics_world& pw)
	{
		for (auto& cmd : pw.material_change_cmd_buffer) {
			m_physics_engine->set_material(cmd.entity, cmd.static_friction, cmd.dynamic_friction, cmd.restitution);
		}
	}

	void physics_system::consume_collider_change_commands(physics_world& pw)
	{
#ifdef _DEBUG
		//std::cout << "SIZE???????????????? -> " << pw.collider_change_cmd_buffer.size() << std::endl;
#endif // _DEBUG

		for (auto& cmd : pw.collider_change_cmd_buffer) 
		{
#ifdef _DEBUG
			std::cout << "Collider change being consumed." << std::endl;
#endif // _DEBUG
			switch (cmd.type)
			{
			case geometry_type::BOX:
			{
				//std::cout << "Collider change being consumedddddddddddd." << cmd.cb.half_extends << std::endl;
				box_geometry bxg = box_geometry(cmd.cb.half_extends);
				if (!bxg.is_valid())
					std::cerr << "[physics_system::consume_collider_change_commands] Box geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, bxg, false);
				break;
			}
			case geometry_type::SPHERE:
			{
				sphere_geometry spg = sphere_geometry(cmd.cs.radius);
				if (!spg.is_valid())
					std::cerr << "[physics_system::consume_collider_change_commands] Sphere geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, spg, false);
				break;
			}
			case geometry_type::CAPSULE:
			{
				capsule_geometry cpg = capsule_geometry(cmd.cc.radius, cmd.cc.half_height);
				if (!cpg.is_valid())
					std::cerr << "[physics_system::consume_collider_change_commands] Capsule geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, cpg, false);
				break;
			}
			default:
				tasy::debugbreak_unreachable("fatal error: invalid geometry type in consume_collider_change_commands");
			}
		}
	}

	void physics_system::consume_sensor_change_commands(physics_world& pw)
	{
		for (auto& cmd : pw.sensor_change_cmd_buffer) 
		{
#ifdef _DEBUG
			std::cout << "Sensor change being consumed." << std::endl;
#endif // _DEBUG

			switch (cmd.type)
			{
			case geometry_type::BOX:
			{
				box_geometry bxg = box_geometry(cmd.cb.half_extends);
				if (!bxg.is_valid())
					std::cerr << "[physics_system::consume_sensor_change_commands] Box geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, bxg, false);
				break;
			}
			case geometry_type::SPHERE:
			{
				sphere_geometry spg = sphere_geometry(cmd.cs.radius);
				if (!spg.is_valid())
					std::cerr << "[physics_system::consume_sensor_change_commands] Sphere geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, spg, false);
				break;
			}
			case geometry_type::CAPSULE:
			{
				capsule_geometry cpg = capsule_geometry(cmd.cc.radius, cmd.cc.half_height);
				if (!cpg.is_valid())
					std::cerr << "[physics_system::consume_sensor_change_commands] Capsule geometry not valid!" << std::endl;
				m_physics_engine->attach_shape(cmd.entity, cpg, false);
				break;
			}
			default:
				tasy::debugbreak_unreachable("fatal error: invalid geometry type in consume_sensor_change_commands");
			}
		}
	}


	void physics_system::consume_entity_change_commands(physics_world& physical_world)
	{
		std::sort(
			physical_world.entity_change_cmd_buffer.begin(), 
			physical_world.entity_change_cmd_buffer.end(),
			[](const entity_change_cmd& a, const entity_change_cmd& b) {
				return a.action < b.action;
			});

		for (auto& cmd : physical_world.entity_change_cmd_buffer) {
			switch (cmd.action)
			{
			case EntityChangeType::ADD:
				m_physics_engine->add_entity_actor_to_scene(cmd.entity);
				break;
			case EntityChangeType::REMOVE:
				m_physics_engine->remove_entity_actor_from_scene(cmd.entity);
				break;
			case EntityChangeType::DESTROY:
				m_physics_engine->destroy_entity_actor(cmd.entity);
				break;
			default:
				tasy::unimplemented_fail("consume_entity_change_commands: only ADD, REMOVE and DESTROY actions are supported for now");
			}
		}
	}

}
