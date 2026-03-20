#include "backend/tasy_physics_engine.hpp"

#include <iostream>


using namespace physx;

namespace tasy {

    physics_engine::physics_engine()
        : m_initialized(false)
    {
    }

    void physics_engine::init()
    {
        if (m_initialized) {
            return; // already initialized
        }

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

    void physics_engine::step_simulation(long long deltaTime)
    {
        const double h = (double)deltaTime / (double)PHYSICS_SUBSTEPS;

        for (int i = 0; i < PHYSICS_SUBSTEPS; ++i) {
            if (gScene) {
                gScene->simulate(physx::PxReal(h));
                gScene->fetchResults(true);
            }
        }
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
        //gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

        PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
        sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
        gDispatcher = PxDefaultCpuDispatcherCreate(2);
        sceneDesc.cpuDispatcher = gDispatcher;
        sceneDesc.filterShader = PxDefaultSimulationFilterShader;

        //// Custom filter shader for contact reports. Implementation in callbacks.cpp
        //sceneDesc.filterShader = contactReportFilterShader;
        //sceneDesc.simulationEventCallback = &gContactReportCallback;
        gScene = gPhysics->createScene(sceneDesc);

        
    }

    void physics_engine::destroy_scene()
    {
        PX_RELEASE(gScene);
    }

}
