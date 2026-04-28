#pragma once

#include <vector>
#include <tasy_physics_debug_data.hpp>
#include <frontend/world/commands/tasy_physics_cmd_components.hpp>
#include <frontend/world/commands/tasy_physics_cmd_forces.hpp>
#include <frontend/world/commands/tasy_physics_cmd_changes.hpp>

#include <hamilton/tasy_vec.hpp>


namespace tasy 
{
	struct physics_world
	{
#ifdef _DEBUG
		// Container for debug data produced by physics engine
		physics_debug_data debug_data_buffer;
#endif //_DEBUG

		// ========================================================================
		// Command buffers
		// ========================================================================
		// components
		//std::vector<add_collider_cmd> add_collider_cmd_buffer {};
		//std::vector<add_sensor_cmd> add_sensor_cmd_buffer {};
		//std::vector<add_material_cmd> add_material_cmd_buffer {};

		std::vector<add_rb_static_cmd> add_rb_static_cmd_buffer {};
		std::vector<add_rb_dynamic_cmd> add_rb_dynamic_cmd_buffer {};
		std::vector<add_rb_kinematic_cmd> add_rb_kinematic_cmd_buffer {};

		// changes
		std::vector<position_change_cmd> position_change_cmd_buffer {};
		//std::vector<scale_change_cmd> scale_change_cmd_buffer {};
		std::vector<orientation_change_cmd> orientation_change_cmd_buffer {};

		std::vector<velocity_change_cmd> velocity_change_cmd_buffer {};
		std::vector<acceleration_change_cmd> acceleration_change_cmd_buffer {};
		std::vector<rotation_world_change_cmd> rotation_world_change_cmd_buffer {};
		std::vector<acc_rotation_world_change_cmd> acc_rotation_world_change_cmd_buffer {};
		std::vector<collider_change_cmd> collider_change_cmd_buffer {};
		std::vector<sensor_change_cmd> sensor_change_cmd_buffer {};
		std::vector<mass_change_cmd> mass_change_cmd_buffer {};
		std::vector<material_change_cmd> material_change_cmd_buffer{};
		std::vector<damping_change_cmd> damping_change_cmd_buffer{};
		std::vector<max_velocity_change_cmd> max_velocity_change_cmd_buffer{};
		std::vector<entity_change_cmd> entity_change_cmd_buffer {};


		// forces
		std::vector<add_force_cmd> add_force_cmd_buffer {};
		std::vector<add_torque_cmd> add_torque_cmd_buffer {};
		std::vector<clear_force_cmd> clear_force_cmd_buffer {};
		std::vector<clear_torque_cmd> clear_torque_cmd_buffer {};
	};
}


