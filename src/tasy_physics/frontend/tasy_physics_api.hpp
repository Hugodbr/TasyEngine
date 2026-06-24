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
		// Creates as physical world associated to a scene in the physics_worlds container.
		// If the scene already has a physical world does nothing.
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene.
		static void destroy_world(physics_engine& physics_engine);

		// Destroy physical entity associated to an ECStasy entity.
		static void destroy_physical_entity(ecs& ecs, entity entity, physics_engine& physics_engine);
		// Declares physicial entity to be removed from the physical world.
		static void mark_to_remove_physical_entity_from_world(entity entity, physics_world& pw);
		// Declares physicial entity to be added to the physical world.
		static void mark_to_add_physical_entity_to_world(entity entity, physics_world& pw);

		static std::pair<vec3_f32, quaternion_f32> get_next_kinematic_transform(physics_system& physics_system, entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp);

		// Immediately forces an update of the physics system.
		static void update_now(ecs& ecs, physics_world& pw, physics_system& physics_system);

		// Removes collider components from an entity.
		static void remove_collider_from_entity(ecs& ecs, entity entity);
		// Removes sensor components from an entity.
		static void remove_sensor_from_entity(ecs& ecs, entity entity);

		// --- FORCES ---
		// Adds a linear force to an entity
		static void add_force(entity ent, physics_world& pw, tasy::vec3<float> force, tasy::force_mode fm);
		// Adds a rotational force (torque) to an entity
		static void add_torque(entity ent, physics_world& pw, tasy::vec3<float> torque, tasy::force_mode fm);
		// Removes linear forces from an entity
		static void clear_forces_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt);
		// Removes linear forces from an entity
		static void clear_all_forces_types(entity ent, physics_world& pw);
		// Removes rotational forces (torques) from an entity. Types to remove may be specified.
		static void clear_torques_of_type(entity ent, physics_world& pw, tasy::force_mode_type fmt);
		// Removes rotational forces (torques) from an entity. Types to remove may be specified.
		static void clear_all_torques_types(entity ent, physics_world& pw);

		// --- AXIS LOCK ---
		// Locks a specified rotational axis for an entity, preventing rotations alongside it.
		static void lock_axis(entity ent, bool state, Axis_Lock lock, physics_engine& physics_engine);

		// --- Enable/disable gravity for dynamic ---
		// Sets whether an entity will be affected by gravity.
		static void set_gravity_active(entity ent, bool active, physics_engine& physics_engine);

		// --- COLLISIONS ---
		// Raycast
		// Casts a ray, using a specified origin and direction.
		static bool check_raycast(physics_engine& physics_engine, const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance);
		// Overlap in different shapes
		// Checks overlap between colliders.
		static bool check_sphere_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities);
		// Checks overlap between colliders.
		static bool check_box_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities);
		// Checks overlap between colliders.
		static bool check_capsule_overlap(physics_engine& physics_engine, const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities);


		// --- SETTERS FOR DYNAMIC BODIES ---
		// Establishes the mass to be used by an entity for physics calculations.
		static void set_mass(entity ent, physics_world& pw, float mass);
	};

}