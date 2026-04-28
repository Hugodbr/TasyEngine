#pragma once

#include <backend/tasy_physics_engine.hpp>
#include <frontend/tasy_physics_system.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <frontend/types/tasy_physics_force_modes.hpp>
#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>
#include <frontend/components/tasy_physics_sensors.hpp>

namespace tasy {

	class physics_api {

		//friend class engine;
		//friend class physics_system;
	public:
		// Creates as physical world associated to a scene in the physics_worlds container
		// If the scene already has a physical world does nothing
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene
		static void destroy_world(physics_engine& physics_engine);

		//
		static void destroy_physical_entity(ecs& ecs, entity entity, physics_engine& physics_engine);
		static void mark_to_remove_physical_entity_from_world(entity entity, physics_world& pw);
		static void mark_to_add_physical_entity_to_world(entity entity, physics_world& pw);

		static std::pair<vec3_f32, quaternion_f32> get_next_kinematic_transform(physics_system& physics_system, entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp);

		//
		static void update_now(ecs& ecs, physics_world& pw, physics_system& physics_system);

		static void remove_collider_from_entity(ecs& ecs, entity entity);
		static void remove_sensor_from_entity(ecs& ecs, entity entity);

		// --- FORCES ---
		static void add_force(entity ent, physics_world& pw, tasy::vec3<float> force, tasy::force_mode fm);
		static void add_torque(entity ent, physics_world& pw, tasy::vec3<float> torque, tasy::force_mode fm);
		static void clear_forces_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt);
		static void clear_all_forces_types(entity ent, physics_world& pw);
		static void clear_torques_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt);
		static void clear_all_torques_types(entity ent, physics_world& pw);

		// --- AXIS LOCK ---
		static void lock_axis(entity ent, bool state, Axis_Lock lock, physics_engine& physics_engine);

		// --- Enable/disable gravity for dynamic ---
		static void set_gravity_active(entity ent, bool active, physics_engine& physics_engine);

		// --- COLLISIONS ---
		// Raycast
		static bool check_raycast(physics_engine& physics_engine, const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance);
		// Overlap in different shapes
		static bool check_sphere_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities);
		static bool check_box_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities);
		static bool check_capsule_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities);


		// --- SETTERS FOR DYNAMIC BODIES ---
		static void set_mass(entity ent, physics_world& pw, float mass);
	};

}