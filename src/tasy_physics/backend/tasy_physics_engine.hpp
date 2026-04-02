#pragma once

// Foundation SDK 
//#include "foundation/PxAlignedMalloc.h"
//#include "foundation/PxAlloca.h"
//#include "foundation/PxAllocatorCallback.h"
//#include "foundation/PxArray.h"
//#include "foundation/PxAssert.h"
//#include "foundation/PxAtomic.h"
//#include "foundation/PxBasicTemplates.h"
//#include "foundation/PxBitAndData.h"
//#include "foundation/PxBitMap.h"
//#include "foundation/PxBitUtils.h"
//#include "foundation/PxBounds3.h"
//#include "foundation/PxBroadcast.h"
//#include "foundation/PxConstructor.h"
//#include "foundation/PxErrorCallback.h"
//#include "foundation/PxErrors.h"
//#include "foundation/PxFlags.h"
//#include "foundation/PxFoundation.h"
//#include "foundation/PxFoundationConfig.h"
//#include "foundation/PxFPU.h"
//#include "foundation/PxHash.h"
//#include "foundation/PxHashMap.h"
//#include "foundation/PxHashSet.h"
//#include "foundation/PxInlineAllocator.h"
//#include "foundation/PxInlineArray.h"
//#include "foundation/PxIntrinsics.h"
//#include "foundation/PxIO.h"
//#include "foundation/PxMat33.h"
//#include "foundation/PxMat44.h"
//#include "foundation/PxMath.h"
//#include "foundation/PxMathIntrinsics.h"
//#include "foundation/PxMathUtils.h"
//#include "foundation/PxMemory.h"
//#include "foundation/PxMutex.h"
#include <foundation/PxPhysicsVersion.h>
//#include "foundation/PxPlane.h"
//#include "foundation/PxPool.h"
#include <foundation/PxPreprocessor.h>
//#include "foundation/PxProfiler.h"
//#include "foundation/PxQuat.h"
//#include "foundation/PxSimpleTypes.h"
//#include "foundation/PxSList.h"
//#include "foundation/PxSocket.h"
//#include "foundation/PxSort.h"
//#include "foundation/PxStrideIterator.h"
//#include "foundation/PxString.h"
//#include "foundation/PxSync.h"
//#include "foundation/PxTempAllocator.h"
//#include "foundation/PxThread.h"
//#include "foundation/PxTime.h"
//#include "foundation/PxTransform.h"
//#include "foundation/PxUnionCast.h"
//#include "foundation/PxUserAllocated.h"
//#include "foundation/PxUtilities.h"
//#include "foundation/PxVec2.h"
//#include "foundation/PxVec3.h"
//#include "foundation/PxVec4.h"
//#include "foundation/PxVecMath.h"
//#include "foundation/PxVecQuat.h"
//#include "foundation/PxVecTransform.h"

////Not physics specific utilities and common code
//#include "common/PxCoreUtilityTypes.h"
//#include "common/PxPhysXCommonConfig.h"
#include "common/PxRenderBuffer.h"
//#include "common/PxBase.h"
//#include "common/PxTolerancesScale.h"
//#include "common/PxTypeInfo.h"
//#include "common/PxStringTable.h"
//#include "common/PxSerializer.h"
//#include "common/PxSerialFramework.h"
//#include "common/PxInsertionCallback.h"

////Task Manager
//#include "task/PxTask.h"

// Cuda Mananger
#if PX_SUPPORT_GPU_PHYSX
#include "gpu/PxGpu.h"
#endif

////Geometry Library
//#include "geometry/PxBoxGeometry.h"
//#include "geometry/PxBVH.h"
//#include "geometry/PxBVHBuildStrategy.h"
//#include "geometry/PxCapsuleGeometry.h"
//#include "geometry/PxConvexMesh.h"
//#include "geometry/PxConvexMeshGeometry.h"
//#include "geometry/PxGeometry.h"
//#include "geometry/PxGeometryHelpers.h"
//#include "geometry/PxGeometryQuery.h"
//#include "geometry/PxHeightField.h"
//#include "geometry/PxHeightFieldDesc.h"
//#include "geometry/PxHeightFieldFlag.h"
//#include "geometry/PxHeightFieldGeometry.h"
//#include "geometry/PxHeightFieldSample.h"
//#include "geometry/PxMeshQuery.h"
//#include "geometry/PxMeshScale.h"
//#include "geometry/PxPlaneGeometry.h"
//#include "geometry/PxSimpleTriangleMesh.h"
//#include "geometry/PxSphereGeometry.h"
//#include "geometry/PxTriangle.h"
//#include "geometry/PxTriangleMesh.h"
//#include "geometry/PxTriangleMeshGeometry.h"
//#include "geometry/PxTetrahedron.h"
//#include "geometry/PxTetrahedronMesh.h"
//#include "geometry/PxTetrahedronMeshGeometry.h"

// PhysX Core SDK
//#include "PxActor.h"
//#include "PxAggregate.h"
//#include "PxArticulationReducedCoordinate.h"
//#include "PxArticulationJointReducedCoordinate.h"
//#include "PxArticulationLink.h"
//#include "PxClient.h"
//#include "PxConeLimitedConstraint.h"
//#include "PxConstraint.h"
//#include "PxConstraintDesc.h"
//#include "PxContact.h"
//#include "PxContactModifyCallback.h"
//#include "PxDeformableSurface.h"
//#include "PxDeformableSurfaceMaterial.h"
//#include "PxDeformableVolume.h"
//#include "PxDeformableVolumeMaterial.h"
//#include "PxDeletionListener.h"
//#include "PxFEMSoftBodyMaterial.h" // deprecated, include PxDeformableVolumeMaterial.h
//#include "PxFiltering.h"
//#include "PxForceMode.h"
//#include "PxLockedData.h"
#include "PxMaterial.h"
//#include "PxParticleBuffer.h"
//#include "PxParticleSystem.h"
//#include "PxPBDParticleSystem.h"
//#include "PxPBDMaterial.h"
#include "PxPhysics.h"
//#include "PxPhysXConfig.h"
//#include "PxQueryFiltering.h"
//#include "PxQueryReport.h"
//#include "PxRigidActor.h"
//#include "PxRigidBody.h"
//#include "PxRigidDynamic.h"
//#include "PxRigidStatic.h"
#include "PxScene.h"
//#include "PxSceneDesc.h"
//#include "PxSceneLock.h"
//#include "PxShape.h"
//#include "PxSimulationEventCallback.h"
//#include "PxSimulationStatistics.h"
//#include "PxSoftBody.h" //deprecated, include PxDeformableVolume.h
//#include "PxVisualizationParameter.h"
//#include "PxPruningStructure.h"

////Character Controller
//#include "characterkinematic/PxBoxController.h"
//#include "characterkinematic/PxCapsuleController.h"
//#include "characterkinematic/PxController.h"
//#include "characterkinematic/PxControllerBehavior.h"
//#include "characterkinematic/PxControllerManager.h"
//#include "characterkinematic/PxControllerObstacles.h"
//#include "characterkinematic/PxExtended.h"

////Cooking (data preprocessing)
//#include "cooking/Pxc.h"
//#include "cooking/PxConvexMeshDesc.h"
//#include "cooking/PxCooking.h"
//#include "cooking/PxTriangleMeshDesc.h"
//#include "cooking/PxBVH33MidphaseDesc.h"
//#include "cooking/PxBVH34MidphaseDesc.h"
//#include "cooking/PxMidphaseDesc.h"

//Extensions to the SDK
//#include "extensions/PxDefaultStreams.h"
#include "extensions/PxExtensionsAPI.h"

////Serialization
//#include "extensions/PxSerialization.h"
//#include "extensions/PxRepXSerializer.h"
//
////Vehicle Simulation
//#include "vehicle2/PxVehicleAPI.h"

////Connecting the SDK to Visual Debugger
//#include "pvd/PxPvdSceneClient.h"
//#include "pvd/PxPvd.h"
//#include "pvd/PxPvdTransport.h"

//#include <PxPhysicsAPI.h>

#include "backend/components/tasy_physics_actor.hpp"
#include "frontend/types/tasy_physics_force_modes.hpp"
#include "frontend/world/tasy_physics_debug_data.hpp"
#include "frontend/components/tasy_physics_colliders.hpp"

#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>


#include <tasy_type_traits.hpp>
#include <tasy_ecs.hpp>
//#include <unordered_map>

namespace tasy 
{
    class physics_engine
    {
    private:
        bool m_initialized;

        double m_fixed_delta_time;

        static constexpr int PHYSICS_SUBSTEPS = 2;

        // TODO investigate razonable number of worker threads
        static constexpr int NUM_THREADS = 3;

        struct Configuration {
            // TODO
            // define substeps and stuff
        };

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
        //ContactReportCallback           gContactReportCallback;

    public:
        physics_engine();
        ~physics_engine() = default;

        void init(double fixed_delta_time);
        void step_simulation();
        void cleanup();

        void create_scene();
        void destroy_scene();

        // Rigidbodies
        // 
        //bool create_rigid_dynamic(tasy::entity entity, tasy::actor actor, tasy::geometry geometry);
    //    bool create_rigid_static(tasy::actor actor);
    //    bool create_rigid_kinematic(tasy::actor actor);

    //    // Collliders
        //bool create_collider_box(tasy::actor actor, tasy::collider_box cb);
    //    bool create_collider_sphere(tasy::actor actor, tasy::vec3_f32 position, tasy::vec3_f32 radius);
    //    // TODO: check physx parameters for a capsule
    //    //bool create_collider_capsule(tasy::actor actor, tasy::vec3_f32 position, tasy::vec3_f32 size);
    //    bool create_collider_plane(tasy::actor actor, tasy::vec3_f32 position, tasy::vec2_f32 size);

    //    // Setters
    //    // Should not be used for bodies that are dynamic
    //    void set_position(tasy::actor actor, tasy::vec3_f32 position);

    //    // Velocity will be set. The nature of the body will be evaluated and its velocity set accordingly
    //    void set_velocity(tasy::actor actor, tasy::vec3_f32 velocity);
    //    // Acceleration will be set. The nature of the body will be evaluated and its acceleration set accordingly
    //    void set_acceleration(tasy::actor actor, tasy::vec3_f32 acceleration);
    //    void set_orientation(tasy::actor actor, tasy::quaternion_f32 orientation);
    //    void set_scale(tasy::actor actor, tasy::vec3_f32 scale);

    //    // Getters
    //    tasy::vec3_f32 get_position(tasy::actor actor);
    //    tasy::vec3_f32 get_velocity(tasy::actor actor);
    //    tasy::vec3_f32 get_acceleration(tasy::actor actor);
    //    tasy::quaternion_f32 get_orientation(tasy::actor actor);
    //    tasy::vec3_f32 get_scale(tasy::actor actor);

    //    void add_force(tasy::actor actor, tasy::force_mode force_mode);
    //    void add_torque(tasy::actor actor, tasy::force_mode force_mode);


        // Debug
        void fill_debug_data(physics_debug_data& debug_data);

    //private:

    //    physx::PxRigidActor* create_actor();
    //    physx::PxRigidActor* destroy_actor();
	};
}


