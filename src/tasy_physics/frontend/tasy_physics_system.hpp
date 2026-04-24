#pragma once

#include "backend/tasy_physics_engine.hpp"
#include "frontend/world/tasy_physics_worlds.hpp"
#include <tasy_ecs.hpp>

namespace tasy {

	// Physics system only stores a physics_engine pointer as data
	// responsable for calling physics engine

	class physics_system {

		friend struct engine;
		friend class physics_api;

		physics_engine* m_physics_engine = nullptr;
		bool m_initialized = false;
		
		// Tolerance within which values are considered equal. Used for dirty check
		static constexpr float tolerance = 0.01f;


		physics_system();
		~physics_system();

		bool init(physics_engine* physics_engine);
		// On Fixed update
		void fixed_update(ecs& engine_ecs_system, physics_world &physical_world);
		void force_update(ecs& engine_ecs_system, physics_world& physical_world);

		std::pair<vec3_f32, quaternion_f32> get_next_kinematic_transform(entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp);


		// =======================================================================================================
		
		// Create actors for entities that don't have it yet.
		void resolve_dirty_bodies(ecs& engine_ecs_system, physics_world& physical_world);

		// Checks all dirty components through ECS queries in each of its submethods and produces commands.
		// NOTE: only entities with a physical component (rigidbody, collider) should be checked
		// Has submethods
		void process_dirty_components(ecs& engine_ecs_system, physics_world &physical_world);

		// Process all commands from world command buffers
		// ! Add component commands have already been processed!
		// Has submethods
		void consume_commands(physics_world &physical_world);

		// 
		void resolve_dirty_materials(ecs& engine_ecs_system, physics_world& physical_world);

		//
		void integrate_kinematic_bodies(ecs& engine_ecs_system);

		// Clear all debug data
		void clear_debug_data(physics_world &physical_world);

		// Removes all collision components from all entities so physics engine can generate collision data this simulation step
		void clear_collision_components(ecs& engine_ecs_system);
		
		// Calls step simulation for physics engine
		void step_simulation();
		
		// Get physx debug data to be rendered by rendering system later
		void fill_debug_buffer(physics_world &physical_world);

		void add_collision_components_and_data(ecs& engine_ecs_system);

		// After the simulation, entites that take part on it will have position, velocity, orientation, acceleration changed due to physical interations. This means that the entities components of those kinds are outdated and need to be written.
		void sync_components(ecs& engine_ecs_system);
		
		// Clears all command buffers of the world, all of them should've already been processed
		void clear_world_cmd_buffers(physics_world &physical_world);

		// =======================================================================================================
		// SUBMETHODS
		// =======================================================================================================
		
		// Verifies entities with rigidbody component that have no actor representation
		void process_dirty_rigidbodies(ecs& engine_ecs_system, physics_world& physical_world);

		// Consume add component commands
		void consume_add_rigidbody_commands(physics_world &physical_world);


		// Process dirty Components TO PRODUCE commands
		//
		void process_dirty_position(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_velocities(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_accelerations(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_orientation(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_max_velocities(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_damping(ecs& engine_ecs_system, physics_world &physical_world);
		// TODO: Scale change must be explicit through an API. That API produces the command.
		//void process_dirty_scale(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_colliders(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_sensors(ecs& engine_ecs_system, physics_world &physical_world);
		void process_dirty_materials(ecs& engine_ecs_system, physics_world &physical_world);


		// Consume commands
		//
		//void consume_add_material_commands(physics_world& physical_world);
		//void consume_add_sensor_commands(physics_world& physical_world);
		//void consume_add_collider_commands(physics_world& physical_world);
		//
		void consume_clear_forces_commands(physics_world &physical_world);
		void consume_clear_torques_commands(physics_world &physical_world);
		void consume_add_force_commands(physics_world &physical_world);
		void consume_add_torque_commands(physics_world &physical_world);
		void consume_position_change_commands(physics_world &physical_world);
		void consume_orientation_change_commands(physics_world &physical_world);
		void consume_velocity_change_commands(physics_world &physical_world);
		void consume_rotation_change_commands(physics_world &physical_world);
		void consume_acceleration_change_commands(physics_world &physical_world);
		void consume_acceleration_rotation_change_commands(physics_world &physical_world);
		void consume_mass_change_commands(physics_world& pw);
		void consume_damping_change_commands(physics_world& pw);
		void consume_max_velocity_change_commands(physics_world& pw);
		void consume_collider_change_commands(physics_world& pw);
		void consume_sensor_change_commands(physics_world& pw);
		void consume_material_change_commands(physics_world& pw);
		void consume_entity_change_commands(physics_world &physical_world);

	};
}