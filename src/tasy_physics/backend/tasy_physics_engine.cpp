#include "backend/tasy_physics_engine.hpp"

#include <backend/types/tasy_physics_sphere_geometry.hpp>
#include <backend/types/tasy_physics_capsule_geometry.hpp>
#include <backend/types/tasy_physics_box_geometry.hpp>

#include <iostream>
#include <string>
#include <algorithm>
#include <tasy_error.hpp>


using namespace physx;

static const PxShapeFlags simulation = PxShapeFlag::eVISUALIZATION | PxShapeFlag::eSCENE_QUERY_SHAPE | PxShapeFlag::eSIMULATION_SHAPE;
static const PxShapeFlags trigger    = PxShapeFlag::eVISUALIZATION | PxShapeFlag::eSCENE_QUERY_SHAPE | PxShapeFlag::eTRIGGER_SHAPE;

namespace tasy {

    physics_engine::physics_engine(Configuration config)
        : m_initialized(false)
        , m_fixed_delta_time(1.0/60.0)
        , m_config(config)
        , gContactReportCallback(this)
    {
    }

    bool physics_engine::init(double fixed_delta_time)
    {
        //Si se llama 2 veces es un error de programacion
        //Eso nunca deberia ocurrir.
        assert(!m_initialized);

        m_fixed_delta_time = fixed_delta_time;

        gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
        tasy::debugbreak_fail_unless(gFoundation != nullptr, "[tasy_physics] PxCreateFoundation failed");
        if (gFoundation == nullptr) {
            std::cerr << "[tasy_physics] PxCreateFoundation failed\n";
            return false;
        }

        // Custom createPhysics function to register additional PhysX modules if needed
        gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(), true);
        if (!gPhysics) {
            gFoundation->release();
            gFoundation = nullptr;
            std::cerr << "[tasy_physics] PxCreatePhysics failed\n";
            return false;
           // tasy::debugbreak_fail_message("[tasy_physics] PxCreatePhysics failed");
        }

        // Default material
        gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);


#ifdef _DEBUG
        std::cout << "Physics Engine initialized." << std::endl; 
#endif // DEBUG

        m_initialized = true;
        return true;
    }

    void physics_engine::step_simulation()
    {

        const double h = m_fixed_delta_time / (double)PHYSICS_SUBSTEPS;

#ifdef _DEBUG
        if (m_fixed_delta_time == 0.0) {
            std::cout << "m_fixed_delta_time at physx == 0" << std::endl;
            return;
        }
#endif // DEBUG

        if (h > 0.0) {
            for (int i = 0; i < PHYSICS_SUBSTEPS; ++i) {
                if (gScene) {
                    gScene->simulate(physx::PxReal(h));
                    gScene->fetchResults(true);
                }
            }
        }

#ifdef _DEBUG
        else {
            std::cout << "m_fixed_delta_time / (double)PHYSICS_SUBSTEPS at physx == 0" << std::endl;
            return;
        }
        //std::cout << "simulated physx " << std::endl;
#endif // DEBUG
    }

    void physics_engine::cleanup()
    {
        m_entity_actor_map.clear();

        // Release in safe order
        if (gScene) {
            destroy_scene();
        }
        PX_RELEASE(gPhysics);
        PX_RELEASE(gFoundation);

        m_initialized = false;

#ifdef _DEBUG
        std::cout << "Physics Engine shutdown." << std::endl;
#endif // DEBUG

    }

    double physics_engine::get_fixed_update_time() const
    {
        return m_fixed_delta_time;
    }

    bool physics_engine::create_scene()
    {
        if (gScene != nullptr) {
            destroy_scene();
        }
        gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

        if (!gMaterial) {
            std::cerr << "Error: no se pudo crear el material de PhysX\n";
            return false;
        }

        PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
        sceneDesc.gravity = m_config.gravity;
        gDispatcher = PxDefaultCpuDispatcherCreate(2);

        if (!gDispatcher) {
            std::cerr << "Error: no se pudo crear el CPU dispatcher de PhysX\n";
            return false;
        }

        sceneDesc.cpuDispatcher = gDispatcher;

        //// Custom filter shader for contact reports. Implementation in callbacks.cpp
        sceneDesc.filterShader = contactReportFilterShader;
        sceneDesc.staticKineFilteringMode = PxPairFilteringMode::eKEEP;
        sceneDesc.simulationEventCallback = &gContactReportCallback;
        gScene = gPhysics->createScene(sceneDesc);

        if (!gScene) {
            std::cerr << "Error: no se pudo crear la escena de PhysX\n";
            return false;
        }

        gScene->setVisualizationParameter(PxVisualizationParameter::eSCALE, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCOLLISION_SHAPES, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCONTACT_POINT, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCONTACT_NORMAL, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eBODY_AXES, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eBODY_LIN_VELOCITY, 1.0f);

        return true;
    }

    void physics_engine::destroy_scene()
    {
        m_entity_actor_map.clear();

        PX_RELEASE(gScene);
        PX_RELEASE(gDispatcher);
        PX_RELEASE(gMaterial);
    }

    bool physics_engine::has_scene()
    {
        return gScene;
    }

    bool physics_engine::add_entity_actor_to_scene(tasy::entity entity)
    {
        assert(gScene && "[physics_engine::add_entity_actor_to_scene] There's NO physx scene!");

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::add_entity_actor_to_scene] Entity is not in the map!");
        if (it == m_entity_actor_map.end())
            return false;

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        assert(rigidactor && "[physics_engine::add_entity_actor_to_scene] Something went wrong. Entity being added to scene but it doesn't have an actor!");
        assert(rigidactor->getScene() != gScene && "[physics_engine::add_entity_actor_to_scene] Entity already has its actor added to the scene. Why adding it again?");
        if (rigidactor->getScene() != gScene)
            gScene->addActor(*rigidactor);

        return true;
    }

    bool physics_engine::remove_entity_actor_from_scene(tasy::entity entity)
    {
        assert(gScene && "[physics_engine::remove_entity_actor_from_scene] There's NO physx scene!");

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::remove_entity_actor_from_scene] Entity is not in the map!");
        if (it == m_entity_actor_map.end())
            return false;

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        assert(rigidactor && "[physics_engine::remove_entity_actor_from_scene] Something went wrong. Entity being removed from scene but it doesn't have an actor!");
        assert(rigidactor->getScene() == gScene && "[physics_engine::remove_entity_actor_from_scene] Entity is being removed from a scene it is not in, why?");
        if (rigidactor && rigidactor->getScene() == gScene)
            gScene->removeActor(*rigidactor);

        return true;
    }

    bool physics_engine::entity_actor_is_at_scene(tasy::entity entity)
    {
        //assert(gScene && "[physics_engine::remove_entity_actor_from_scene] There's NO physx scene!");

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::remove_entity_actor_from_scene] Entity is not in the map!");
        if (it == m_entity_actor_map.end())
            return false;

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        //assert(rigidactor && "[physics_engine::remove_entity_actor_from_scene] Something went wrong. Entity being removed from scene but it doesn't have an actor!");
        //assert(rigidactor->getScene() == gScene && "[physics_engine::remove_entity_actor_from_scene] Entity is being removed from a scene it is not in, why?");
        if (rigidactor && rigidactor->getScene() == gScene)
            return true;

        return false;
    }

    bool physics_engine::entity_has_actor(entity entity)
    {
        auto it = m_entity_actor_map.find(entity);
        return it != m_entity_actor_map.end();
    }

    bool physics_engine::entity_rb_is_of_type(entity entity, RigidBodyType type)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::entity_rb_is_of_type] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        return a_actor->rb_type == type;
    }

    bool physics_engine::entity_has_collision_shape(entity entity)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::entity_rb_is_of_type] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        return a_actor->collision_shape;
    }

    bool physics_engine::entity_has_trigger_shape(entity entity)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::entity_has_trigger_shape] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        return a_actor->trigger_shape;
    }

    void physics_engine::set_gravity_active_for_rb_dynamic(entity ent, bool active)
    {
        auto it = m_entity_actor_map.find(ent);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_gravity_active_for_rb_dynamic] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::set_gravity_active_for_rb_dynamic] Entity " << ent << " is trying to set gravity in physx but it's not dynamic!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::set_gravity_active_for_rb_dynamic] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::set_gravity_active_for_rb_dynamic] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        a_dynamic->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, !active);
    }

    bool physics_engine::destroy_entity_actor(tasy::entity entity)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::destroy_entity_actor] Entity is not in the map!");

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        assert(rigidactor && "[physics_engine::destroy_entity_actor] Something went wrong. Entity actor being destroyed but it doesn't have an actor!");
        if (rigidactor && rigidactor->getScene() == gScene)
            gScene->removeActor(*rigidactor);

        m_entity_actor_map.erase(it); // unique_ptr -> actor -> rigid_actor -> release()
        return true;
    }

    // Rigidbodies
    //
    bool physics_engine::create_rigid_dynamic(tasy::entity entity)
    {
        bool created_rb_dyn = create_pxrigidactor(entity, RigidBodyType::DYNAMIC);
        assert(created_rb_dyn && "[create_rigid_dynamic] Something went wrong when creating a pxrigidactor.");

        return created_rb_dyn;
    }

    bool physics_engine::create_rigid_static(tasy::entity entity)
    {
        bool created_rb_static = create_pxrigidactor(entity, RigidBodyType::STATIC);
        assert(created_rb_static && "[create_rigid_static] Something went wrong when creating a pxrigidactor.");

        return created_rb_static;
    }

    bool physics_engine::create_rigid_kinematic(tasy::entity entity)
    {
        bool created_rb_kinematic = create_pxrigidactor(entity, RigidBodyType::KINEMATIC);
        assert(created_rb_kinematic && "[create_rigid_kinematic] Something went wrong when creating a pxrigidactor.");

        return created_rb_kinematic;
    }


    bool physics_engine::attach_shape(tasy::entity entity, const tasy::geometry& geometry, bool is_trigger)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::attach_shape] Entity is not in the map!");
        if (it == m_entity_actor_map.end())
            return false;

        PxShape* shape;

        switch (geometry.get_type()) 
        {
            case geometry_type::BOX: 
            {
                const tasy::box_geometry* box = dynamic_cast<const tasy::box_geometry*>(&geometry);

                assert(box && "[physics_engine::attach_shape] Invalid geometry type: not a box!");
                assert(box->is_valid() && "[physics_engine::attach_shape] Invalid geometry type box!");

                shape = gPhysics->createShape(
                    PxBoxGeometry(box->half_extents.x(), box->half_extents.y(), box->half_extents.z()),
                    *gMaterial,
                    true,
                    is_trigger ? trigger : simulation);
                break;
            }
            case geometry_type::SPHERE:
            {
                const tasy::sphere_geometry* sph = dynamic_cast<const tasy::sphere_geometry*>(&geometry);

                assert(sph && "[physics_engine::attach_shape] Invalid geometry type: not a sphere!");
                assert(sph->is_valid() && "[physics_engine::attach_shape] Invalid geometry type sphere!");

                shape = gPhysics->createShape(
                    PxSphereGeometry(sph->radius),
                    *gMaterial,
                    true,
                    is_trigger ? trigger : simulation);
                break;
            }
            case geometry_type::CAPSULE:
            {
                const tasy::capsule_geometry* cap = dynamic_cast<const tasy::capsule_geometry*>(&geometry);

                assert(cap && "[physics_engine::attach_shape] Invalid geometry type: not a capsule!");
                assert(cap->is_valid() && "[physics_engine::attach_shape] Invalid geometry type capsule!");

                shape = gPhysics->createShape(
                    PxCapsuleGeometry(cap->radius, cap->half_height),
                    *gMaterial,
                    true,
                    is_trigger ? trigger : simulation);
                // to make y the height
                shape->setLocalPose(PxTransform(PxQuat(PxHalfPi, PxVec3(0, 0, 1))));

                break;
            }
            default:
                std::cout << "[physics_engine::attach_shape] Unsupported collider type." << std::endl;
                return false;
        }

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        assert(rigidactor && "[physics_engine::attach_shape] Something went wrong. Entity actor doesn't have an actor!");

        if (shape) 
        {
            if ((is_trigger && it->second->trigger_shape) ||
               (!is_trigger && it->second->collision_shape)) 
            {
                    std::cout << "[physics_engine::attach_shape] [WARNING] Collider being attached with same nature (trigger/collision) as one this entity already has. Probably because of shape change, which is fine. The current shape will be overwritten." << std::endl;
                    // std::cout << "1num shapes= " << rigidactor->getNbShapes() << std::endl;

                    if (is_trigger) {
                        rigidactor->detachShape(*it->second->trigger_shape);
                        it->second->trigger_shape = nullptr;
                    }
                    else {
                        rigidactor->detachShape(*it->second->collision_shape);
                        it->second->collision_shape = nullptr;
                    }
                    // std::cout << "2num shapes= " << rigidactor->getNbShapes() << std::endl;

            }

            is_trigger ? it->second->trigger_shape = shape : it->second->collision_shape = shape;
            rigidactor->attachShape(*shape);
            shape->release();

            // std::cout << "3num shapes= " << rigidactor->getNbShapes() << std::endl;
        }
        else {
            return false;
        }

        return true;
    }

    bool physics_engine::detach_shape(tasy::entity entity, bool is_trigger)
    {
#ifdef _DEBUG
        is_trigger ? 
            std::cout << "[physics_engine::detach_shape] Detaching trigger shape." << std::endl 
            : std::cout << "[physics_engine::detach_shape] Detaching collider shape." << std::endl;
#endif // _DEBUG

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::dettach_collider] Entity is not in the map!");

        physx::PxRigidActor* rigidactor = it->second->rigid_actor.get();
        assert(rigidactor && "[physics_engine::dettach_collider] Something went wrong. Entity actor doesn't have an actor!");

        if (is_trigger) {
            rigidactor->detachShape(*it->second->trigger_shape);
            it->second->trigger_shape = nullptr;
        }
        else {
            rigidactor->detachShape(*it->second->collision_shape);
            it->second->collision_shape = nullptr;
        }

        return true;
    }

    bool physics_engine::set_density(entity entity, float density)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_density] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::set_density] Entity " << entity << " is trying to set density in physx but it's not dynamic!" << std::endl;
            return false;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::set_density] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::set_density] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxRigidBodyExt::updateMassAndInertia(*a_dynamic, density);

        return true;
    }

    bool physics_engine::set_mass(entity entity, float mass)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_mass] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::set_mass] Entity " << entity << " is trying to set mass in physx but it's not dynamic!" << std::endl;
            return false;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::set_mass] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::set_mass] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxRigidBodyExt::setMassAndUpdateInertia(*a_dynamic, mass);

        return true;
    }

    bool physics_engine::set_material(entity entity, float static_friction, float dynamic_friction, float restitution)
    {
        if (restitution < 0.0f || restitution > 1.0f) {
            std::cout << "[physics_engine::set_material] Restitution invalid, clamping to [0,1]" << std::endl;
            restitution = std::clamp(restitution, 0.0f, 1.0f);
        }

        PxMaterial* new_material = gPhysics->createMaterial(static_friction, dynamic_friction, restitution);

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_material] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        a_actor->collision_shape->setMaterials(&new_material, 1);

        new_material->release();

        return true;
    }

    bool physics_engine::delete_material(entity entity)
    {
#ifdef _DEBUG
        std::cout << "[physics_engine::delete_material] Deleting material and setting default." << std::endl;
#endif // _DEBUG

        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_material] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        a_actor->collision_shape->setMaterials(&gMaterial, 1);

        return true;
    }

    void physics_engine::set_position(entity entity, tasy::vec3_f32 position)
    {
#ifdef _DEBUG
        std::cout << "[physics_engine::set_position][WARNING] Entity " << entity << " is trying to have its position set. This is fine to initial setup, but shouldn't be used to move any body. Statics shouldn't be moved; Dynamics should be simulated by forces of some king; Kinematics use targets to move." << std::endl;
#endif // _DEBUG

        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_position] Entity is not in the map!");

        const actor* a_actor = it->second.get();
        PxRigidActor* a_rigid_actor = a_actor->rigid_actor.get();

        PxQuat current_quat = a_rigid_actor->getGlobalPose().q;
        a_actor->rigid_actor->setGlobalPose(PxTransform(
            PxVec3(position.x(), position.y(), position.z()),
            current_quat
        ));
    }

    void physics_engine::set_velocity(entity entity, tasy::vec3_f32 velocity)
    {
        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_velocity] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_velocity] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_velocity] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            a_dynamic->setLinearVelocity(PxVec3(velocity.x(), velocity.y(), velocity.z()));
            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_velocity] Entity " << entity << " is trying to set velocity in physx but it's kinematic! Kinematic bodies velocity are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_velocity] Entity " << entity << " is trying to set velocity in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_velocity] Entity " + std::to_string(entity) + " is trying to set velocity in physx but it has no rigidbody!");
        }

    }

    void physics_engine::set_rotation(entity entity, tasy::vec3_f32 velocity)
    {
        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_rotation] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_rotation] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_rotation] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            a_dynamic->setAngularVelocity(PxVec3(velocity.x(), velocity.y(), velocity.z()));
            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_rotation] Entity " << entity << " is trying to set rotation in physx but it's kinematic! Kinematic bodies rotation are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_rotation] Entity " << entity << " is trying to set rotation in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_rotation] Entity " + std::to_string(entity) + " is trying to set rotation in physx but it has no rigidbody!");
        }
    }

    void physics_engine::set_orientation(entity entity, tasy::quaternion_f32 orientation)
    {
#ifdef _DEBUG
        //std::cout << "[physics_engine::set_orientation][WARNING] Entity " << entity << " is trying to have its orientation set. This is fine to initial setup, but shouldn't be used to rotate any body. Statics shouldn't be moved; Dynamics should be simulated by forces of some king; Kinematics use targets to move." << std::endl;
#endif // _DEBUG

        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_orientation] Entity is not in the map!");

        const actor* a_actor = it->second.get();
        PxRigidActor* a_rigid_actor = a_actor->rigid_actor.get();

        PxVec3 current_pos = a_rigid_actor->getGlobalPose().p;
        PxQuat new_orientaion(orientation.i, orientation.j, orientation.k, orientation.r);

        PX_ASSERT(new_orientaion.isSane());

        a_actor->rigid_actor->setGlobalPose(PxTransform(
            current_pos,
            new_orientaion
        ));
    }

    void physics_engine::set_scale(entity entity, tasy::vec3_f32 scale)
    {
        (void)entity;
        (void)scale;
    }

    void physics_engine::set_max_linear_velocity(entity entity, float velocity)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_max_linear_velocity] Entity is not in the map!");
         if (it == m_entity_actor_map.end())
             return;

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_max_linear_velocity] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_max_linear_velocity] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            PxReal maxVel = std::min(c, velocity);

            a_dynamic->setMaxLinearVelocity(maxVel);
            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_max_linear_velocity] Entity " << entity << " is trying to set linear max velocity in physx but it's kinematic! Kinematic bodies linear max velocity are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_max_linear_velocity] Entity " << entity << " is trying to set linear max velocity in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_max_linear_velocity] Entity " + std::to_string(entity) + " is trying to set linear max velocity in physx but it has no rigidbody!");
        }
    }

    void physics_engine::set_max_angular_velocity(entity entity, float rotation)
    {
        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_max_angular_velocity] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_max_angular_velocity] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_max_angular_velocity] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            PxReal maxVel = std::min(c, rotation);

            a_dynamic->setMaxAngularVelocity(maxVel);
            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_max_angular_velocity] Entity " << entity << " is trying to set angular max velocity in physx but it's kinematic! Kinematic bodies angular max velocity are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_max_angular_velocity] Entity " << entity << " is trying to set angular max velocity in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_max_angular_velocity] Entity " + std::to_string(entity) + " is trying to set angular max velocity in physx but it has no rigidbody!");
        }
    }

    void physics_engine::set_linear_damping(entity entity, float damp_coef)
    {
        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_linear_damping] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_linear_damping] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_linear_damping] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            //Protection just in case. A negative damping can cause errors
            damp_coef = std::max(0.0f, damp_coef);

            // std::cout << "setting linear damping" << std::endl;
            a_dynamic->setLinearDamping(damp_coef);
            // std::cout << "IS linear damping" << get_linear_damping(entity) << std::endl;

            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_linear_damping] Entity " << entity << " is trying to set linear damping in physx but it's kinematic! Kinematic bodies linear damping are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_linear_damping] Entity " << entity << " is trying to set linear damping in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_linear_damping] Entity " + std::to_string(entity) + " is trying to set linear damping in physx but it has no rigidbody!");
        }
    }

    void physics_engine::set_angular_damping(entity entity, float damp_coef)
    {
        auto it = m_entity_actor_map.find(entity);
        // if (it == m_entity_actor_map.end())
        //     return;
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_angular_damping] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        switch (a_actor->rb_type) {
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
            assert(rigid_actor && "[physics_engine::set_angular_damping] rigid_actor is nullptr!");

            physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
            assert(a_dynamic && "[physics_engine::set_angular_damping] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

            //Protection just in case. A negative damping can cause errors
            damp_coef = std::max(0.0f, damp_coef);

            a_dynamic->setAngularDamping(damp_coef);
            break;
        }
        case RigidBodyType::KINEMATIC:
            std::cout << "[physics_engine::set_angular_damping] Entity " << entity << " is trying to set angular damping in physx but it's kinematic! Kinematic bodies angular damping are not set in physx." << std::endl;
            return;
        case RigidBodyType::STATIC:
            std::cout << "[physics_engine::set_angular_damping] Entity " << entity << " is trying to set angular damping in physx but it's static! Are you drunk?" << std::endl;
            return;
        default:
            tasy::debugbreak_fail_message("[physics_engine::set_angular_damping] Entity " + std::to_string(entity) + " is trying to set angular damping in physx but it has no rigidbody!");
        }
    }

    void physics_engine::set_kinematic_body_target(entity entity, vec3_f32 position, quaternion_f32 orientation)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::set_kinematic_body_target] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        assert(a_actor->rb_type == RigidBodyType::KINEMATIC && "[physics_engine::set_kinematic_body_target] Entity is trying to update kinematic in physx but it's NOT KINEMATIC!");

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::set_kinematic_body_target] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_kinematic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_kinematic && "[physics_engine::set_kinematic_body_target] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxVec3 pos(position.x(), position.y(), position.z());
        PxQuat quat(orientation.i, orientation.j, orientation.k, orientation.r);
        PxTransform destination(pos, quat);

        a_kinematic->setKinematicTarget(destination);        
    }

    float physics_engine::get_mass(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_mass] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        assert(a_actor->rb_type == RigidBodyType::DYNAMIC && "[physics_engine::get_mass] Entity is trying to GET mass in physx but it's not dynamic!");

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_mass] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_mass] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        return a_dynamic->getMass();
    }

    float physics_engine::get_material_static_friction(entity entity) const
    {
        return get_material(entity).getStaticFriction();
    }

    float physics_engine::get_material_dynamic_friction(entity entity) const
    {
        return get_material(entity).getDynamicFriction();
    }

    float physics_engine::get_material_restitution(entity entity) const
    {
        return get_material(entity).getRestitution();
    }

    tasy::vec3_f32 physics_engine::get_position(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_position] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        PxVec3 a_pos = a_actor->rigid_actor->getGlobalPose().p;

        return { a_pos.x, a_pos.y, a_pos.z };
    }

    tasy::vec3_f32 physics_engine::get_velocity(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_velocity] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_velocity] Entity " << entity << " is trying to GET velocity in physx but it's not dynamic! Velocity comes from physx only for dynamic bodies" << std::endl;
            return vec3_f32();
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_velocity] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_velocity] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxVec3 a_vel = a_dynamic->getLinearVelocity();

        return { a_vel.x, a_vel.y, a_vel.z };
    }

    float physics_engine::get_max_velocity(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_max_velocity] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_max_velocity] Entity " << entity << " is trying to GET max velocity in physx but it's not dynamic! Velocity comes from physx only for dynamic bodies" << std::endl;
            return 0.0f;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_max_velocity] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_max_velocity] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        float a_vel = a_dynamic->getMaxLinearVelocity();

        return a_vel;
    }

    tasy::vec3_f32 physics_engine::get_rotation(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_rotation] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_rotation] Entity " << entity << " is trying to GET rotation in physx but it's not dynamic! Rotation comes from physx only for dynamic bodies" << std::endl;
            return vec3_f32();
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_rotation] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_rotation] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxVec3 a_rot = a_dynamic->getAngularVelocity();

        return { a_rot.x, a_rot.y, a_rot.z };
    }

    float physics_engine::get_max_rotation(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_max_rotation] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_max_rotation] Entity " << entity << " is trying to GET max rotation (angular velocity) in physx but it's not dynamic! Velocity comes from physx only for dynamic bodies" << std::endl;
            return 0.0f;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_max_rotation] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_max_rotation] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        float a_vel = a_dynamic->getMaxAngularVelocity();

        return a_vel;
    }

    tasy::vec3_f32 physics_engine::get_acceleration(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_acceleration] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_acceleration] Entity " << entity << " is trying to GET acceleration in physx but it's not dynamic! Acceleration comes from physx only for dynamic bodies" << std::endl;
            return vec3_f32();
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_acceleration] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_acceleration] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxVec3 a_acc = a_dynamic->getLinearAcceleration();

        return { a_acc.x, a_acc.y, a_acc.z };
    }

    tasy::vec3_f32 physics_engine::get_angular_acceleration(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_angular_acceleration] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_angular_acceleration] Entity " << entity << " is trying to GET angular acceleration in physx but it's not dynamic! Acceleration comes from physx only for dynamic bodies" << std::endl;
            return vec3_f32();
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_angular_acceleration] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_angular_acceleration] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        PxVec3 a_ang_acc = a_dynamic->getAngularAcceleration();

        return { a_ang_acc.x, a_ang_acc.y, a_ang_acc.z };
    }

    tasy::vec3_f32 physics_engine::get_scale(entity entity) const
    {
        (void)entity;

        return tasy::vec3_f32();
    }

    tasy::quaternion_f32 physics_engine::get_orientation(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_orientation] Entity is not in the map!");

        const actor* a_actor = it->second.get();
        PxTransform a_t = a_actor->rigid_actor->getGlobalPose();
        quaternion_f32 a_orientation = { a_t.q.x, a_t.q.y, a_t.q.z, a_t.q.w };
            
        return a_orientation;
    }

    float physics_engine::get_linear_damping(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_linear_damping] Entity is not in the map!");

        actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_linear_damping] Entity " << entity
                << " is not dynamic to be adding a force to it!" << std::endl;
            return 0.0f;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_linear_damping] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_linear_damping] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        return a_dynamic->getLinearDamping();
    }

    float physics_engine::get_angular_damping(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_angular_damping] Entity is not in the map!");

        actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::get_angular_damping] Entity " << entity
                << " is not dynamic to be adding a force to it!" << std::endl;
            return 0.0f;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::get_angular_damping] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::get_angular_damping] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        return a_dynamic->getAngularDamping();
    }

    tasy::collider_box physics_engine::get_box_collider_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_box_collider_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::collider_box box = tasy::make_collider_box_default();

        physx::PxGeometryHolder holder = a_actor->collision_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eBOX && "[physics_engine::get_box_collider_dim] Should a box!");

        box.half_extends = { holder.box().halfExtents.x, holder.box().halfExtents.y, holder.box().halfExtents.z };

        return box;
    }

    tasy::collider_sphere physics_engine::get_sphere_collider_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_sphere_collider_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::collider_sphere sphere = tasy::make_collider_sphere_default();

        physx::PxGeometryHolder holder = a_actor->collision_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eSPHERE && "[physics_engine::get_sphere_collider_dim] Should a sphere!");

        sphere.radius = holder.sphere().radius;

        return sphere;
    }

    tasy::collider_capsule physics_engine::get_capsule_collider_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_capsule_collider_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::collider_capsule capsule = tasy::make_collider_capsule_default();

        physx::PxGeometryHolder holder = a_actor->collision_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eCAPSULE && "[physics_engine::get_capsule_collider_dim] Should a capsule!");

        capsule.radius = holder.capsule().radius;
        capsule.half_height = holder.capsule().halfHeight;

        return capsule;
    }

    tasy::sensor_box physics_engine::get_box_sensor_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_box_sensor_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::sensor_box box = tasy::make_sensor_box_default();

        physx::PxGeometryHolder holder = a_actor->trigger_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eBOX && "[physics_engine::get_box_sensor_dim] Should a box!");

        box.half_extends = { holder.box().halfExtents.x, holder.box().halfExtents.y, holder.box().halfExtents.z };

        return box;
    }

    tasy::sensor_sphere physics_engine::get_sphere_sensor_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_sphere_sensor_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::sensor_sphere sphere = tasy::make_sensor_sphere_default();

        physx::PxGeometryHolder holder = a_actor->trigger_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eSPHERE && "[physics_engine::get_sphere_sensor_dim] Should a sphere!");

        sphere.radius = holder.sphere().radius;

        return sphere;
    }

    tasy::sensor_capsule physics_engine::get_capsule_sensor_dim(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_capsule_sensor_dim] Entity is not in the map!");

        actor* a_actor = it->second.get();

        tasy::sensor_capsule capsule = tasy::make_sensor_capsule_default();

        physx::PxGeometryHolder holder = a_actor->trigger_shape->getGeometry();

        assert(holder.getType() == physx::PxGeometryType::eCAPSULE && "[physics_engine::get_capsule_sensor_dim] Should a capsule!");

        capsule.radius = holder.capsule().radius;
        capsule.half_height = holder.capsule().halfHeight;

        return capsule;
    }

    void physics_engine::add_force(entity entity, vec3_f32 force, tasy::force_mode force_mode)
    {
        auto it = m_entity_actor_map.find(entity);
        if (it == m_entity_actor_map.end()) {
            std::cout << "[physics_engine::addForce][WARNING] Entity is not in the map: " << entity << ". Trying to apply a force to an entity that does not have a rigidbody." << std::endl;
            return;
        }
        actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::add_force] Entity " << entity
                << " is not dynamic to be adding a force to it!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::add_force] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::add_force] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        physx::PxVec3 px_force(force.x(), force.y(), force.z());

        switch (force_mode) {
        case tasy::force_mode::ACCELERATION:
            a_dynamic->addForce(px_force, physx::PxForceMode::eACCELERATION);
            break;
        case tasy::force_mode::FORCE:
            a_dynamic->addForce(px_force, physx::PxForceMode::eFORCE);
            break;
        case tasy::force_mode::IMPULSE:
            a_dynamic->addForce(px_force, physx::PxForceMode::eIMPULSE);
            break;
        case tasy::force_mode::VELOCITY:
            a_dynamic->addForce(px_force, physx::PxForceMode::eVELOCITY_CHANGE);
            break;
        default:
			tasy::debugbreak_unreachable("fatal error: invalid force mode");
        }
    }

    void physics_engine::add_torque(entity entity, vec3_f32 torque, tasy::force_mode force_mode)
    {
        auto it = m_entity_actor_map.find(entity);
        if (it == m_entity_actor_map.end()) {
            std::cout << "[physics_engine::addForce][WARNING] Entity is not in the map: " << entity << ". Trying to apply a torque to an entity that does not have a rigidbody." << std::endl;
            return;
        } 

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::add_torque] Entity " << entity << " is not dynamic to be adding a torque to it!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::add_torque] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::add_torque] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        switch (force_mode) {
        case force_mode::ACCELERATION:
            a_dynamic->addTorque(PxVec3(torque.x(), torque.y(), torque.z()), PxForceMode::eACCELERATION);
            break;

        case force_mode::FORCE:
            a_dynamic->addTorque(PxVec3(torque.x(), torque.y(), torque.z()), PxForceMode::eFORCE);
            break;

        case force_mode::IMPULSE:
            a_dynamic->addTorque(PxVec3(torque.x(), torque.y(), torque.z()), PxForceMode::eIMPULSE);
            break;

        case force_mode::VELOCITY:
            a_dynamic->addTorque(PxVec3(torque.x(), torque.y(), torque.z()), PxForceMode::eVELOCITY_CHANGE);
            break;
        default:
            tasy::debugbreak_unreachable("fatal error: invalid force mode");
        }
    }

    void physics_engine::clear_forces(entity entity, force_mode mode)
    {
        auto it = m_entity_actor_map.find(entity);
        if (it == m_entity_actor_map.end()) {
            std::cout << "[physics_engine::addForce][WARNING] Entity is not in the map: " << entity << ". Trying to clear forces to an entity that does not have a rigidbody." << std::endl;
            return;
        }

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::clear_force] Entity " << entity << " is not dynamic to be clearing forces!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::clear_forces] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::clear_forces] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        if (mode == force_mode::ACCELERATION || mode == force_mode::FORCE)
            a_dynamic->clearForce(PxForceMode::eFORCE);
        else
            a_dynamic->clearForce(PxForceMode::eIMPULSE);
    }

    void physics_engine::clear_torques(entity entity, force_mode mode)
    {
        auto it = m_entity_actor_map.find(entity);
        if (it == m_entity_actor_map.end()) {
            std::cout << "[physics_engine::addForce][WARNING] Entity is not in the map: " << entity << ". Trying to claer torques to an entity that does not have a rigidbody." << std::endl;
            return;
        }

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::clear_torques] Entity " << entity << " is not dynamic to be clearing torques!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::clear_torques] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::clear_torques] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        if (mode == force_mode::ACCELERATION || mode == force_mode::FORCE)
            a_dynamic->clearTorque(PxForceMode::eFORCE);
        else
            a_dynamic->clearTorque(PxForceMode::eIMPULSE);
    }

    bool physics_engine::create_pxrigidactor(tasy::entity entity, RigidBodyType rbType)
    {
        assert(m_entity_actor_map.find(entity) == m_entity_actor_map.end() 
        && "[physics_engine::create_pxrigidactor] Entity already has rigidbody!");

        PxRigidActorPtr ra(nullptr);
        physx::PxTransform t(physx::PxIdentity);

        switch (rbType)
        {
        case RigidBodyType::STATIC:
        {
            physx::PxRigidStatic* rigid = gPhysics->createRigidStatic(t);
            ra.reset(static_cast<physx::PxRigidActor*>(rigid));
            break;
        }
        case RigidBodyType::DYNAMIC:
        {
            physx::PxRigidDynamic* rigid = gPhysics->createRigidDynamic(t);
            ra.reset(static_cast<physx::PxRigidActor*>(rigid));
            break;
        }
        case RigidBodyType::KINEMATIC:
        {
            physx::PxRigidDynamic* rigid = gPhysics->createRigidDynamic(t);
            if (rigid) {
                rigid->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, true);
            }
            ra.reset(static_cast<physx::PxRigidActor*>(rigid));
            break;
        }
        default:
            std::cout << "[physics_engine::create_pxrigidactor] Unsupported RigidBodyType." << std::endl;
            return false;
        }

        if (!ra) {
            std::cout << "[physics_engine::create_pxrigidactor] Failed to create PhysX actor." << std::endl;
            return false;
        }

        ra->userData = new physx_user_data;
        static_cast<physx_user_data*>(ra->userData)->entity = entity;

        auto actor = std::make_unique<tasy::actor>();
        actor->entity = entity;
        actor->rb_type = rbType;
        actor->rigid_actor = std::move(ra);

        m_entity_actor_map.emplace(entity, std::move(actor));

        return true;
    }

    const PxMaterial& physics_engine::get_material(entity entity) const
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::get_material] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        PxMaterial* buff[1];
        a_actor->collision_shape->getMaterials(buff, 1);

        return *buff[0];
    }

    // Debug Data
    //
    void physics_engine::fill_debug_data(physics_debug_data& debug_data)
    {
        const PxRenderBuffer& rb = gScene->getRenderBuffer();

        for (PxU32 i = 0; i < rb.getNbLines(); i++)
        {
            const PxDebugLine& line = rb.getLines()[i];

            uint32_t c0 = line.color0;

            //uint8_t r0 = (c0 >> 16) & 0xFF;
            //uint8_t g0 = (c0 >> 8) & 0xFF;
            //uint8_t b0 = (c0) & 0xFF;

            // TODO: Cast Px color to material

            debug_data.debug_data_lines_buffer.push_back(
                debug_data_line(
                    vec3_f32{ static_cast<float>(line.pos0.x), static_cast<float>(line.pos0.y), static_cast<float>(line.pos0.z) },
                    vec3_f32{ static_cast<float>(line.pos1.x), static_cast<float>(line.pos1.y), static_cast<float>(line.pos1.z) },
                    c0
                    ));
        }

        //std::cout << "size of debug: " << debug_data.debug_data_lines_buffer.size() << std::endl;
    }

    collision_report physics_engine::get_collision_report()
    {
        //if (m_collision_report.data.size() > 0)
        //    std::cout << "-START COLLSION REPORT PHYSICS ENGINE------------SIZE : " << m_collision_report.data.size()  <<  std::endl;

        collision_report report = std::move(m_collision_report);
        m_collision_report = {};

         //for (auto r : report.data) {
         //    std::cout << "----------------------------" << std::endl;
         //    std::cout << "REPORT COLLISION: en1 " << r.this_entity << " ent1 this " << std::endl;
         //    std::cout << "REPORT COLLISION: en1 " << r.other_entity << " ent2 other "   << std::endl;
         //    std::cout << "----------------------------" << std::endl;
         //}

        //std::cout << "-EEEEEEEND COLLSION REPORT PHYSICS ENGINE------------" << std::endl;

        return report;
    }

    void physics_engine::notifyContact(physx::PxActor* actor1, physx::PxActor* actor2, vec3_f32 normal)
    {
        auto* ud1 = static_cast<physx_user_data*>(actor1->userData);
        auto* ud2 = static_cast<physx_user_data*>(actor2->userData);

        // Nullprt means entity does not exist anymore, so notify is discarded
        if (!ud1 || !ud2) 
            return;

        m_collision_report.data.push_back({ ud1->entity, ud2->entity, ContactType::CONTACT, normal });
        m_collision_report.data.push_back({ ud2->entity, ud1->entity, ContactType::CONTACT, -normal });
//#ifdef _DEBUG
           //std::cout << "NOTIFY CONTACT COLLISION: en1 " << ud1->entity << " ent2 " << ud2->entity <<" \n";
           //std::cout << "NOTIFY CONTACT COLLISION: en1 " << normal <<" \n";
           //std::cout << "NOTIFY CONTACT COLLISION: en2 " << -normal <<" \n";
           //std::cout << "-end notify-" << std::endl;
//#endif //_DEBUG
    }

    void physics_engine::notifyContact_between_entities(entity ent1, entity ent2)
    {
        auto it1 = m_entity_actor_map.find(ent1);
        assert(it1 != m_entity_actor_map.end() && "[physics_engine::add_entity_actor_to_scene] Entity is not in the map!");
        if (it1 == m_entity_actor_map.end())
            return;
        auto it2 = m_entity_actor_map.find(ent2);
        assert(it2 != m_entity_actor_map.end() && "[physics_engine::add_entity_actor_to_scene] Entity is not in the map!");
        if (it2 == m_entity_actor_map.end())
            return;

        physx::PxRigidActor* rigidactor1 = it1->second->rigid_actor.get();
        physx::PxRigidActor* rigidactor2 = it2->second->rigid_actor.get();

        notifyContact(rigidactor1, rigidactor2, {});
    }

    void physics_engine::notifyTriggerEnter(physx::PxTriggerPair* pairs, physx::PxU32 count)
    {
        for (physx::PxU32 i = 0; i < count; ++i) {
            auto* ud_trigger = static_cast<physx_user_data*>(pairs[i].triggerActor->userData);
            auto* ud_other = static_cast<physx_user_data*>(pairs[i].otherActor->userData);

            // Nullprt means entity does not exist anymore, so notify is discarded
            if (!ud_trigger || !ud_other) // Entity was deleted? Continue
                continue;

            m_collision_report.data.push_back({ ud_trigger->entity, ud_other->entity, ContactType::TRIGGER_ENTER, vec3_f32{0.0f, 0.0f, 0.0f} });

            //  std::cout << "enter trigger: en1 " << ud_trigger->entity << " ent2 " << ud_other->entity << " \n";

        }
    }

    void physics_engine::notifyTriggerExit(physx::PxTriggerPair* pairs, physx::PxU32 count)
    {
        for (physx::PxU32 i = 0; i < count; ++i) {
            auto* ud_trigger = static_cast<physx_user_data*>(pairs[i].triggerActor->userData);
            auto* ud_other = static_cast<physx_user_data*>(pairs[i].otherActor->userData);

            // Nullprt means entity does not exist anymore, so notify is discarded
            if (!ud_trigger || !ud_other) // Entity was deleted? Continue
                continue;

            m_collision_report.data.push_back({ ud_trigger->entity, ud_other->entity, ContactType::TRIGGER_EXIT, vec3_f32{0.0f, 0.0f, 0.0f} });

            // std::cout << "enter exit: en1 " << ud_trigger->entity << " ent2 " << ud_other->entity << " \n";

        }
    }

    bool physics_engine::check_raycast(const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance)
    {
        //Saves raycast information in buffer Hit
        //PxRaycastBuffer saves info like:
        //- hit.block: first actor collided in the littlest distance.
        //- hit.hasBlock: there is collision or not.
        physx::PxRaycastBuffer hit;

        //Transform data to vector3 in Physx format
        physx::PxVec3 pxOrigin(origin.x(), origin.y(), origin.z());
        physx::PxVec3 pxDir(dir.x(), dir.y(), dir.z());
        pxDir.normalize();

        //Use Raycast from Physx
        bool status = gScene->raycast(pxOrigin, pxDir, distance, hit);

        //Checks collision (hit.hasBlock determines the existance of the collision)
        if (status && hit.hasBlock) {

            //Returns the entity collided
            physx::PxActor* actor = hit.block.actor;

            physx_user_data* usedData = static_cast<physx_user_data*>(actor->userData);
            hitEntity = usedData->entity;

            //Distance to impact
            hitDistance = hit.block.distance; 

            //There was a collision
            return true;
        }

        //Default is false
        return false;
    }

    bool physics_engine::check_sphere_overlap(const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities)
    {
        //Saves raycast information in buffer Hit
        //PxOverlapBuffer saves info like:
        //- getNbTouches: Max number of touches
        //- getTouches: The real collision
        physx::PxOverlapHit hitBufferData[64];
        physx::PxOverlapBuffer hitBuffer(hitBufferData, 64);

        //Transform data to vector3 in Physx format
        physx::PxVec3 pxCenter(center.x(), center.y(), center.z());
        physx::PxSphereGeometry sphereGeom(radius);
        physx::PxTransform transform(pxCenter);

        //Use Overlap from Physx
        bool status = gScene->overlap(sphereGeom, transform, hitBuffer);

        //Checks collision
        if (status) {
            // Clean entities list before filling again
            hitEntities.clear();

            //Check all actors that overlapped with us, and add them to the entities list
            for (PxU32 i = 0; i < hitBuffer.getNbTouches(); ++i) {
                PxActor* actor = hitBuffer.getTouches()[i].actor;

                auto* ud = static_cast<physx_user_data*>(actor->userData);
                hitEntities.push_back(ud->entity);
            }

            //There was a collision
            return true;
        }

        //Default is false
        return false;
    }

    bool physics_engine::check_box_overlap(const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities)
    {
        //Saves raycast information in buffer Hit
        //PxOverlapBuffer saves info like:
        //- getNbTouches: Max number of touches
        //- getTouches: The real collision
        physx::PxOverlapHit hitBufferData[64];
        physx::PxOverlapBuffer hitBuffer(hitBufferData, 64);

        //Transform data to vector3 in Physx format
        physx::PxVec3 pxCenter(center.x(), center.y(), center.z());
        physx::PxVec3 pxHalf(halfSide.x(), halfSide.y(), halfSide.z());
        physx::PxBoxGeometry boxGeom(pxHalf);
        physx::PxTransform transform(pxCenter);

        //Use Overlap from Physx
        bool status = gScene->overlap(boxGeom, transform, hitBuffer);

        //Checks collision
        if (status) {
            // Clean entities list before filling again
            hitEntities.clear();

            //Check all actors that overlapped with us, and add them to the entities list
            for (PxU32 i = 0; i < hitBuffer.getNbTouches(); ++i) {
                PxActor* actor = hitBuffer.getTouches()[i].actor;

                auto* ud = static_cast<physx_user_data*>(actor->userData);
                hitEntities.push_back(ud->entity);
            }

            //There was a collision
            return true;
        }

        //Default is false
        return false;
    }

    bool physics_engine::check_box_overlap_pose(const tasy::vec3<float>& center, const tasy::quaternion<float>& orientation, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities)
    {
        //Saves raycast information in buffer Hit
        //PxOverlapBuffer saves info like:
        //- getNbTouches: Max number of touches
        //- getTouches: The real collision
        physx::PxOverlapHit hitBufferData[64];
        physx::PxOverlapBuffer hitBuffer(hitBufferData, 64);

        //Transform data to vector3 in Physx format
        physx::PxVec3 pxCenter(center.x(), center.y(), center.z());
        physx::PxQuat pxOrientation(orientation.i, orientation.j, orientation.k, orientation.r);
        physx::PxVec3 pxHalf(halfSide.x(), halfSide.y(), halfSide.z());
        physx::PxBoxGeometry boxGeom(pxHalf);
        physx::PxTransform transform(pxCenter, pxOrientation);

        //Use Overlap from Physx
        bool status = gScene->overlap(boxGeom, transform, hitBuffer);

        //Checks collision
        if (status) {
            // Clean entities list before filling again
            hitEntities.clear();

            //Check all actors that overlapped with us, and add them to the entities list
            for (PxU32 i = 0; i < hitBuffer.getNbTouches(); ++i) {
                PxActor* actor = hitBuffer.getTouches()[i].actor;

                auto* ud = static_cast<physx_user_data*>(actor->userData);
                hitEntities.push_back(ud->entity);
            }

            //There was a collision
            return true;
        }

        //Default is false
        return false;
    }

    bool physics_engine::check_capsule_overlap(const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities)
    {
        //Saves raycast information in buffer Hit
        //PxOverlapBuffer saves info like:
        //- getNbTouches: Max number of touches
        //- getTouches: The real collision
        physx::PxOverlapHit hitBufferData[64];
        physx::PxOverlapBuffer hitBuffer(hitBufferData, 64);

        //Transform data to vector3 in Physx format
        physx::PxVec3 pxCenter(center.x(), center.y(), center.z());
        physx::PxCapsuleGeometry capsuleGeom(radius, halfHeight);
        physx::PxTransform transform(pxCenter);

        //Use Overlap from Physx
        bool status = gScene->overlap(capsuleGeom, transform, hitBuffer);

        //Checks collision
        if (status) {
            // Clean entities list before filling again
            hitEntities.clear();

            //Check all actors that overlapped with us, and add them to the entities list
            for (PxU32 i = 0; i < hitBuffer.getNbTouches(); ++i) {
                PxActor* actor = hitBuffer.getTouches()[i].actor;

                auto* ud = static_cast<physx_user_data*>(actor->userData);
                hitEntities.push_back(ud->entity);
            }

            //There was a collision
            return true;
        }

        //Default is false
        return false;
    }

    void physics_engine::lock_axis(entity entity, bool value, Axis_Lock lock)
    {
        auto it = m_entity_actor_map.find(entity);
        assert(it != m_entity_actor_map.end() && "[physics_engine::lock_axis] Entity is not in the map!");

        const actor* a_actor = it->second.get();

        if (a_actor->rb_type != RigidBodyType::DYNAMIC) {
            std::cout << "[physics_engine::lock_axis] Entity " << entity << " is trying to set density in physx but it's not dynamic!" << std::endl;
            return;
        }

        physx::PxRigidActor* rigid_actor = a_actor->rigid_actor.get();
        assert(rigid_actor && "[physics_engine::lock_axis] rigid_actor is nullptr!");

        physx::PxRigidDynamic* a_dynamic = rigid_actor->is<physx::PxRigidDynamic>();
        assert(a_dynamic && "[physics_engine::lock_axis] Actor says DYNAMIC but PhysX actor is not PxRigidDynamic!");

        switch (lock) {
        case Axis_Lock::LOCK_LINEAR_X:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_LINEAR_X, value);
            break;
        case Axis_Lock::LOCK_LINEAR_Y:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_LINEAR_Y, value);
            break;
        case Axis_Lock::LOCK_LINEAR_Z:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_LINEAR_Z, value);
            break;
        case Axis_Lock::LOCK_ANGULAR_X:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_ANGULAR_X, value);
            break;
        case Axis_Lock::LOCK_ANGULAR_Y:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_ANGULAR_Y, value);
            break;
        case Axis_Lock::LOCK_ANGULAR_Z:
            a_dynamic->setRigidDynamicLockFlag(PxRigidDynamicLockFlag::eLOCK_ANGULAR_Z, value);
            break;
        }
        

    }

}
