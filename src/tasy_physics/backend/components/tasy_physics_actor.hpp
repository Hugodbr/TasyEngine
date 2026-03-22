#include <PxRigidActor.h>

#include <vector>


namespace tasy
{
	// Component to be added to a physical entity so physx engine knows what actor corresponds to what tasy entity 
	struct actor {
		physx::PxRigidActor* rigid_actor = nullptr;
		//std::vector<physx::PxShape*> shapes{};
	};
}
