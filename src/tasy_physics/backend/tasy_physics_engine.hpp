#pragma once

// Foundation SDK 
#include "foundation/PxMath.h"
#include "foundation/PxMathIntrinsics.h"
#include "foundation/PxMathUtils.h"
#include <foundation/PxPhysicsVersion.h>
#include <foundation/PxPreprocessor.h>
#include "common/PxRenderBuffer.h"

// Cuda Mananger
#if PX_SUPPORT_GPU_PHYSX
#include "gpu/PxGpu.h"
#endif

//Geometry Library
#include "geometry/PxBoxGeometry.h"
#include "geometry/PxCapsuleGeometry.h"
#include "geometry/PxGeometry.h"
#include "geometry/PxGeometryHelpers.h"
#include "geometry/PxGeometryQuery.h"
#include "geometry/PxSphereGeometry.h"


// PhysX Core SDK
#include "PxForceMode.h"
#include "PxMaterial.h"
#include "PxPhysics.h"
#include "PxRigidActor.h"
#include "PxRigidBody.h"
#include "PxRigidDynamic.h"
#include "PxRigidStatic.h"
#include "PxScene.h"
#include "PxShape.h"
#include "PxSimulationEventCallback.h"

//Extensions to the SDK
#include "extensions/PxExtensionsAPI.h"


#include "backend/tasy_physics_actor.hpp"
#include "backend/tasy_physics_callbacks.hpp"
#include "frontend/types/tasy_physics_force_modes.hpp"
#include <tasy_physics_debug_data.hpp>
#include "frontend/components/tasy_physics_colliders.hpp"
#include "backend/types/tasy_physics_geometry.hpp"

#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>

#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_velocity.hpp>
#include <tasy_acceleration.hpp>

#include <tasy_type_traits.hpp>
#include <tasy_entity.hpp>
#include <tasy_ecs.hpp>

#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_sensors.hpp>
#include <frontend/components/tasy_physics_collision_data.hpp>

#include <vector>
#include <unordered_map>

using namespace physx;

namespace tasy 
{
    struct engine;
    class physics_api;

    struct Configuration {
        PxVec3 gravity = PxVec3(0.0f, -9.8f, 0.0f);
    };

    struct collision_report {
        std::vector<collision_data> data{};
    };

    class physics_engine
    {
        friend struct engine;
        friend class physics_system;
        friend class physics_api;
        friend class contact_report_callback;

        bool m_initialized;

        double m_fixed_delta_time;

        static constexpr float c = 299792458.0f; // max velocity (source: Einstein)

        static constexpr int PHYSICS_SUBSTEPS = 2;

        // TODO investigate razonable number of worker threads
        static constexpr int NUM_THREADS = 3;

        Configuration m_config{};

        // 'Foundation' is the base for all PhysX SDK objects.
        physx::PxFoundation* gFoundation = nullptr;
        // Memory allocator for foundation that PhysX uses internally.
        physx::PxDefaultAllocator gAllocator;
        // Handles warning and error messages from PhysX.
        physx::PxDefaultErrorCallback gErrorCallback;

        // PxPhysics: The main physics SDK object.
        // Provides all functions to create physical objects, scenes, materials, etc.
        tasy_maybe_unused physx::PxPhysics* gPhysics = nullptr;
        // PxMaterial: Define how surfaces interact (static/dynamic friction, restitution)
        tasy_maybe_unused physx::PxMaterial* gMaterial = nullptr;

        // PxCpuDispatcher: Dispatches tasks to CPU worker threads.
        // Run physics tasks in parallel on multiple threads.
        physx::PxDefaultCpuDispatcher* gDispatcher = nullptr;
        // PxScene: Container for all physical objects and simulation => "The World"
        physx::PxScene* gScene = nullptr;

        // PxSimulationEventCallback: Custom callback class to handle simulation events.
        // Two actors colliding, trigger events, constraint breaks, etc.
        contact_report_callback gcontact_report_callback;

        // Container to store collisions that happend after a simulation step
        collision_report m_collision_report{};

        // Entity map: what entity is what actor in physx
        std::unordered_map<tasy::entity, std::unique_ptr<tasy::actor>> m_entity_actor_map;

        //////////////////////////////////////////////////////////////////////////////////////
        //////////////////////////////////////////////////////////////////////////////////////

        physics_engine(Configuration config = {});
        ~physics_engine() = default;

        bool init(double fixed_delta_time);
        void step_simulation();
        void cleanup();

        // Time
        //
        double get_fixed_update_time() const;

        // Scene
        //
        bool create_scene();
        void destroy_scene();
        bool has_scene();

        // Add/remove actor to/from scene
        //
        bool add_entity_actor_to_scene(tasy::entity entity);
        bool remove_entity_actor_from_scene(tasy::entity entity);
        bool entity_actor_is_at_scene(tasy::entity entity);

        // Check if an entity has an actor representation in physx
        bool entity_has_actor(entity entity);
        // Returns whether a rb is the in param type
        bool entity_rb_is_of_type(entity entity, RigidBodyType type);

        bool entity_has_collision_shape(entity entity);
        bool entity_has_trigger_shape(entity entity);

        // Activate or deactivate dynamic actor gravity
        void set_gravity_active_for_rb_dynamic(entity ent, bool active);

        // Destroy actor permanently
        //
        bool destroy_entity_actor(tasy::entity entity);

        // Rigidbodies
        // 
        bool create_rigid_dynamic(tasy::entity entity);
        bool create_rigid_static(tasy::entity entity);
        bool create_rigid_kinematic(tasy::entity entity);

        // Collliders
        //
        bool attach_shape(tasy::entity entity, const tasy::geometry &geometry, bool is_trigger);
        bool detach_shape(tasy::entity entity, bool is_trigger);

        // Setters
        //
        bool set_density(entity entity, float density);
        bool set_mass(entity entity, float mass);

        bool set_material(entity entity, float static_friction, float dynamic_friction, float restitution);
        bool delete_material(entity entity);

        /**
        \brief This operation teleports bodies and, thus, dangerous. Should be used to set initial position, or sparingly to dynamic bodies.
        */
        void set_position(entity entity, tasy::vec3_f32 position);

        /**
        \brief Authoritative movement for DYNAMIC bodies. Overwrites the velocity, ignores forces and doesn't go through solver.
        */
        void set_velocity(entity entity, tasy::vec3_f32 velocity);

        /**
        \brief Authoritative movement for DYNAMIC bodies. Overwrites the rotation (angular velocity), ignores forces and doesn't go through solver.
        */
        void set_rotation(entity entity, tasy::vec3_f32 velocity);

        // Might not be needed:
        //void set_acceleration(entity entity, tasy::vec3_f32 acceleration);

        void set_orientation(entity entity, tasy::quaternion_f32 orientation);
        void set_scale(entity entity, tasy::vec3_f32 scale);

        void set_max_linear_velocity(entity entity, float velocity);
        void set_max_angular_velocity(entity entity, float rotation);

        void set_linear_damping(entity entity, float damp_coef);
        void set_angular_damping(entity entity, float damp_coef);

        /**
        \brief Updates the future target for the kinematic body. 
        \note Delta time is fixed. Orientation normalized please
        \note Movement is explicit. Physx need to be told where to put the kinematic body next.
        */
        void set_kinematic_body_target(entity entity, vec3_f32 position, quaternion_f32 orientation);

        // Getters
        //
        float get_mass(entity entity) const;
        float get_material_static_friction(entity entity) const;
        float get_material_dynamic_friction(entity entity) const;
        float get_material_restitution(entity entity) const;
        tasy::vec3_f32 get_position(entity entity) const;
        tasy::vec3_f32 get_velocity(entity entity) const;
        float get_max_velocity(entity entity) const;
        tasy::vec3_f32 get_rotation(entity entity) const;
        float get_max_rotation(entity entity) const;
        tasy::vec3_f32 get_acceleration(entity entity) const;
        tasy::vec3_f32 get_angular_acceleration(entity entity) const;
        tasy::quaternion_f32 get_orientation(entity entity) const;
        float get_linear_damping(entity entity) const;
        float get_angular_damping(entity entity) const;

        tasy::collider_box get_box_collider_dim(entity entity) const;
        tasy::collider_sphere get_sphere_collider_dim(entity entity) const;
        tasy::collider_capsule get_capsule_collider_dim(entity entity) const;

        tasy::sensor_box get_box_sensor_dim(entity entity) const;
        tasy::sensor_sphere get_sphere_sensor_dim(entity entity) const;
        tasy::sensor_capsule get_capsule_sensor_dim(entity entity) const;


        // Forces : let physics produce motion
        //
        // Adds a linear force to an entity
        void add_force(entity entity, vec3_f32 force, tasy::force_mode force_mode);
        // Adds a rotational force (torque) to an entity
        void add_torque(entity entity, vec3_f32 torque, tasy::force_mode force_mode);
        /**
        \brief Clears the accumulated forces (sets the accumulated force back to zero).
        \param[in] mode The mode to use when clearing the force(force or acceleration)/impulse(impulse or velocity change).
        */
        void clear_forces(entity entity, force_mode mode);
        /**
        \brief Clears the accumulated torques (sets the accumulated torque back to zero).
        \param[in] mode The mode to use when clearing the torque(force or acceleration)/impulse(impulse or velocity change).
        */
        void clear_torques(entity entity, force_mode mode);


        // Debug
        // Prepares all debug data to be used. Includes colliders, axes and velocity.
        void fill_debug_data(physics_debug_data& debug_data);

        // Collision
        // returns a copy of the collsion report and clears current one
        collision_report get_collision_report();


        // Contact
        // 
        // Notification methods called by contact_report_callback
        void notifyContact(physx::PxActor* actor1, physx::PxActor* actor2, vec3_f32 normal);
        void notifyContact_between_entities(entity ent1, entity ent2);
        void notifyTriggerEnter(physx::PxTriggerPair* pairs, physx::PxU32 count);
        void notifyTriggerExit(physx::PxTriggerPair* pairs, physx::PxU32 count);

        // Non-Physical Collsions
        //Raycast works projecting a line from the origin towards the direction given
        bool check_raycast(const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance);
        
        //Overlap works with the intersection between several geometries
        // Checks overlap between colliders.
        bool check_sphere_overlap(const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities);
        // Checks overlap between colliders.
        bool check_box_overlap(const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities);
        // Checks overlap between colliders.
        bool check_box_overlap_pose(const tasy::vec3<float>& center, const tasy::quaternion<float>& orientation, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities);
        // Checks overlap between colliders.
        bool check_capsule_overlap(const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities);

        // Locks a specified rotational axis for an entity, preventing rotations alongside it.
        void lock_axis(entity ent, bool state, Axis_Lock lock);

        /**
        \brief Creates a PxRigidActor for an entity.
        \return True if operation is successful.
        */
        bool create_pxrigidactor(tasy::entity entity, RigidBodyType rbType);

        // Retrieves the PhysX material used by an entity.
        const PxMaterial& get_material(entity entity) const;
	};
}


