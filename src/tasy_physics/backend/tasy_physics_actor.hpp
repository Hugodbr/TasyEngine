#include <vector>
#include <memory>

#include <tasy_ecs.hpp>

#include <PxRigidActor.h>


namespace tasy
{
	enum class RigidBodyType {
		NONE = 0,
		STATIC = 1,
		DYNAMIC = 2,
		KINEMATIC = 3
	};

	// Very fucking important to always use this struct as the userData for PxRigidActorPtr because of the deleter
	struct physx_user_data {
		entity entity;
	};

	struct PxRigidActorDeleter {
		void operator()(physx::PxRigidActor* p) const {
			if (p) {
				delete static_cast<physx_user_data*>(p->userData);
				p->userData = nullptr;
				p->release();
			}
		}
	};

	using PxRigidActorPtr = std::unique_ptr<physx::PxRigidActor, PxRigidActorDeleter>;

	struct actor {
		entity entity{};
		RigidBodyType rb_type = RigidBodyType::NONE;
		PxRigidActorPtr rigid_actor = nullptr;
		physx::PxShape* collision_shape = nullptr;
		physx::PxShape* trigger_shape = nullptr;
		// TODO collision group
	};

}
