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

	public:
		// Creates as physical world associated to a scene in the physics_worlds container
		// If the scene already has a physical world does nothing
		static void create_world(physics_engine& physics_engine);

		// Destoy physical world associated to a scene
		static void destroy_world(physics_engine& physics_engine);

		// Produces commands to perform these actions when its safe
		static void mark_to_destroy_physical_entity(ecs& ecs, entity entity, physics_world& pw);
		static void mark_to_remove_physical_entity_from_world(entity entity, physics_world& pw);
		static void mark_to_add_physical_entity_to_world(entity entity, physics_world& pw);

		static std::pair<vec3_f32, quaternion_f32> get_next_kinematic_transform(physics_system& physics_system, entity entity, double delta_time, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp);

		//
		static void update_now(ecs& ecs, physics_world& pw, physics_system& physics_system);

		// --- RIGIDBODY ---
		// User adds the rb component with default configuration and maybe configuring next after adding to the entity.
		static void add_rb_cmp(ecs& ecs, entity ent, physics_world& pw, RigidBodyType rb_type);
		// If the component is created and configured, and THEN passed as parameter when adding the rb component.
		static void add_rb_static_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_static& rs_cmp);
		static void add_rb_dynamic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_dynamic& rd_cmp);
		static void add_rb_kinematic_cmp(ecs& ecs, entity ent, physics_world& pw, rigidbody_kinematic& rk_cmp);

		// AABB collider or sensor
		static void add_collider_cmp(ecs& ecs, entity ent, physics_world& pw, geometry_type geo_type, vec3_f32 aabb, bool sensor = false);

		// --- COLLIDERS ---
		//Box shape
		static void add_box_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_box cb_cmp);
		//Sphere shape
		static void add_sphere_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_sphere cs_cmp);
		//Capsule shape
		static void add_capsule_collider_cmp(ecs& ecs, entity ent, physics_world& pw, collider_capsule cc_cmp);
		//Remove current collider shape
		static void remove_collider_shape(entity ent, physics_engine& physics_engine);
		//Remove current sensor shape
		static void remove_sensor_shape(entity ent, physics_engine& physics_engine);

		// --- SENSORS ---
		//Box shape
		static void add_box_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_box sb_cmp);
		//Sphere shape
		static void add_sphere_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_sphere ss_cmp);
		//Capsule shape
		static void add_capsule_sensor_cmp(ecs& ecs, entity ent, physics_world& pw, sensor_capsule sc_cmp);

		// --- MATERIAL ---
		static void add_default_material_cmp(ecs& ecs, entity ent, physics_world& pw);
		static void add_material_cmp(ecs& ecs, entity ent, physics_world& pw, const physics_material& pm);
		static void remove_material(entity ent, physics_engine& physics_engine);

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
		static void set_linear_damping(entity ent, physics_world& pw, float lDamping);
		static void set_angular_damping(entity ent, physics_world& pw, float aDamping);
		static void set_max_linear_velocity(entity ent, physics_world& pw, float maxLVel);
		static void set_max_angular_velocity(entity ent, physics_world& pw, float MaxAVel);
	};

}