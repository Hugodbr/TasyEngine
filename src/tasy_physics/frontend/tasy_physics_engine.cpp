#include "tasy_physics_engine.hpp"

#include <iostream>


using namespace physx;

namespace tasy 
{
    tasy_physics_engine::tasy_physics_engine()
        : m_initialized(false)
        , m_debug_mode(false)
    {
    }

    void tasy_physics_engine::init(double fixed_time_step, bool debug_mode)
    {
        if (m_initialized) {
            return; // already initialized
        }

        m_fixed_time_step = fixed_time_step;
        m_debug_mode = debug_mode;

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

        //gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

        //PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
        //sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);
        gDispatcher = PxDefaultCpuDispatcherCreate(2);
        //sceneDesc.cpuDispatcher = gDispatcher;

        //// Custom filter shader for contact reports. Implementation in callbacks.cpp
        //sceneDesc.filterShader = contactReportFilterShader;
        //sceneDesc.simulationEventCallback = &gContactReportCallback;
        //gScene = gPhysics->createScene(sceneDesc);

#ifdef _DEBUG
        std::cout << "Physics Engine initialized." << std::endl; 
#endif // DEBUG
    }

    void tasy_physics_engine::step_simulation(double deltaTime)
    {
        const double h = deltaTime / (double)PHYSICS_SUBSTEPS;

        for (int i = 0; i < PHYSICS_SUBSTEPS; ++i) {
            if (gScene) {
                gScene->simulate(physx::PxReal(h));
                gScene->fetchResults(true);
            }
        }
    }

    void tasy_physics_engine::cleanup_physics()
    {
        // Release in safe order
        PX_RELEASE(gScene);
        PX_RELEASE(gDispatcher);
        PX_RELEASE(gPhysics);
        PX_RELEASE(gFoundation);

        m_initialized = false;

#ifdef _DEBUG
        std::cout << "Physics Engine shutdown." << std::endl;
#endif // DEBUG

    }

    void tasy_physics_engine::process_command()
    {
    }

}
