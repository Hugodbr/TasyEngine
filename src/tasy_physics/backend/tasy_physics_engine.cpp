#include "backend/tasy_physics_engine.hpp"

#include <iostream>


using namespace physx;

namespace tasy {

    physics_engine::physics_engine()
        : m_initialized(false)
    {
    }

    void physics_engine::init(double fixed_delta_time)
    {
        if (m_initialized) {
            return; // already initialized
        }

        m_fixed_delta_time = fixed_delta_time;

        gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);
        if (!gFoundation) {
            std::cerr << "PxCreateFoundation failed!" << std::endl;
            m_initialized = false;
            return;
        }


        // Custom createPhysics function to register additional PhysX modules if needed
        gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(), true);

        if (!gPhysics) {
            std::cerr << "PxCreateBasePhysics failed!" << std::endl;
            // cleanup partial init
            if (gFoundation) { gFoundation->release(); gFoundation = nullptr; }
            m_initialized = false;
            return;
        }

        gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

        //PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
        //sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
        //gDispatcher = PxDefaultCpuDispatcherCreate(2);
        //sceneDesc.cpuDispatcher = gDispatcher;

        //// Custom filter shader for contact reports. Implementation in callbacks.cpp
        //sceneDesc.filterShader = contactReportFilterShader;
        //sceneDesc.simulationEventCallback = &gContactReportCallback;
        //gScene = gPhysics->createScene(sceneDesc);

#ifdef _DEBUG
        std::cout << "Physics Engine initialized." << std::endl; 
#endif // DEBUG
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
        // Release in safe order
        if (gScene) {
            destroy_scene();
        }
        PX_RELEASE(gDispatcher);
        PX_RELEASE(gPhysics);
        PX_RELEASE(gFoundation);

        m_initialized = false;

#ifdef _DEBUG
        std::cout << "Physics Engine shutdown." << std::endl;
#endif // DEBUG

    }

    void physics_engine::create_scene()
    {
        if (gScene != nullptr) {
            destroy_scene();
        }
        gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

        PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
        sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
        gDispatcher = PxDefaultCpuDispatcherCreate(2);
        sceneDesc.cpuDispatcher = gDispatcher;
        sceneDesc.filterShader = PxDefaultSimulationFilterShader;

        //// Custom filter shader for contact reports. Implementation in callbacks.cpp
        //sceneDesc.filterShader = contactReportFilterShader;
        //sceneDesc.simulationEventCallback = &gContactReportCallback;
        gScene = gPhysics->createScene(sceneDesc);

        gScene->setVisualizationParameter(PxVisualizationParameter::eSCALE, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCOLLISION_SHAPES, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCONTACT_POINT, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eCONTACT_NORMAL, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eBODY_AXES, 1.0f);
        gScene->setVisualizationParameter(PxVisualizationParameter::eBODY_LIN_VELOCITY, 1.0f);
    }

    void physics_engine::destroy_scene()
    {
        PX_RELEASE(gScene);
    }

    //bool physics_engine::create_collider_box(tasy::actor actor, tasy::collider_box cb)
    //{
    //    PxShape* shape = gPhysics->createShape(PxBoxGeometry(cb.half_x, cb.half_y, cb.half_z), *gMaterial);
    //    if (!shape)
    //        return false;

    //    if (!actor.rigid_actor)
    //        shape->userData = actor.rigid_actor;
    //    else {
    //        actor.rigid_actor->attachShape(*shape);
    //        //actor.shapes.push_back(shape);
    //    }
    //    // TODO OFFSET
    //    //shape->setLocalPose(PxTransform(cb.offset, PxQuat()));
    //}



    //bool physics_engine::create_rigid_dynamic(tasy::entity entity, tasy::actor actor, tasy::geometry geometry)
    //{
    //    // Actor already exists
    //    if (actor.rigid_actor) {
    //        actor.rigid_actor->userData = &entity;
    //    }
    //    // Register ator in scene
    //    else {

    //    }
    //    return false;
    //}

    void physics_engine::fill_debug_data(physics_debug_data& debug_data)
    {
        const PxRenderBuffer& rb = gScene->getRenderBuffer();

        for (PxU32 i = 0; i < rb.getNbLines(); i++)
        {
            const PxDebugLine& line = rb.getLines()[i];

            PxU32 c0 = line.color0;

            uint8_t r0 = (c0 >> 16) & 0xFF;
            uint8_t g0 = (c0 >> 8) & 0xFF;
            uint8_t b0 = (c0) & 0xFF;

            PxU32 c1 = line.color1;

            uint8_t r1 = (c1 >> 16) & 0xFF;
            uint8_t g1 = (c1 >> 8) & 0xFF;
            uint8_t b1 = (c1) & 0xFF;

            debug_data.debug_data_lines_buffer.push_back(
                debug_data_line(
                    vec3_f32{ static_cast<float>(line.pos0.x), static_cast<float>(line.pos0.y), static_cast<float>(line.pos0.z) },
                    vec3_f32{ static_cast<float>(r0), static_cast<float>(g0), static_cast<float>(b0) },
                    vec3_f32{ static_cast<float>(line.pos1.x), static_cast<float>(line.pos1.y), static_cast<float>(line.pos1.z) },
                    vec3_f32{ static_cast<float>(r1), static_cast<float>(g1), static_cast<float>(b1) }
                ));
        }
    }

}
