#include "backend/tasy_physics_callbacks.hpp"

#include "backend/tasy_physics_engine.hpp"


namespace tasy {

	// =========================================================================================
	// contact_report_filter_shader Function Implementation
	// =========================================================================================

	physx::PxFilterFlags contact_report_filter_shader(
		physx::PxFilterObjectAttributes attributes0, physx::PxFilterData filterData0,
		physx::PxFilterObjectAttributes attributes1, physx::PxFilterData filterData1,
		physx::PxPairFlags& pairFlags, const void* constantBlock, physx::PxU32 constantBlockSize)
	{
		// PX_UNUSED macro to avoid compiler warnings for unused parameters:
		PX_UNUSED(attributes0);
		PX_UNUSED(attributes1);
		PX_UNUSED(filterData0);
		PX_UNUSED(filterData1);
		PX_UNUSED(constantBlockSize);
		PX_UNUSED(constantBlock);

		/* Description of possible pairFlags settings:
		=========== eSOLVE_CONTACT =====================
		Description: Generate physical collision response.
		// Apply normal physics response (bounce, friction, etc.)
		-> without this flag, objects will pass through each other.

		=========== eDETECT_DISCRETE_CONTACT ============
		Description: Detect discrete collisions (once per simulation step)
		-> makes PhysX evaluate contact points per tick.

		=========== eNOTIFY_TOUCH_FOUND =================
		Description: Notify when a contact is first detected between two objects.
		-> calls onContact() - useful for one-time events like playing a sound effect.

		=========== eNOTIFY_TOUCH_PERSISTS ==============
		Description: Call onContact() for each simulation step while the contact persists
		-> useful for continuous effects like applying damage over time.

		=========== eNOTIFY_CONTACT_POINTS ==============
		Description: Call onContact() for each contact point with per-point data.
		-> provides detailed contact information (position, normal, impulse, etc.).
		*/

		// Trigger shapes only report overlap begin/end
		if (physx::PxFilterObjectIsTrigger(attributes0) || physx::PxFilterObjectIsTrigger(attributes1))
		{
			pairFlags = physx::PxPairFlag::eNOTIFY_TOUCH_FOUND
				| physx::PxPairFlag::eNOTIFY_TOUCH_LOST
				| physx::PxPairFlag::eDETECT_DISCRETE_CONTACT;
			return physx::PxFilterFlag::eDEFAULT;
		}

		// all initial and persisting reports for everything, with per-point data
		// pairFlags is set to all options bellow using bitwise OR operator '|'
		pairFlags = physx::PxPairFlag::eSOLVE_CONTACT
			| physx::PxPairFlag::eDETECT_DISCRETE_CONTACT
			| physx::PxPairFlag::eNOTIFY_TOUCH_FOUND      // Call onContact when a contact first occurs
			| physx::PxPairFlag::eNOTIFY_TOUCH_LOST	      // Call onContact when a contact ends
			| physx::PxPairFlag::eNOTIFY_TOUCH_PERSISTS   // Call onContact for each simulation step while the contact persists
			| physx::PxPairFlag::eNOTIFY_CONTACT_POINTS;  // Call onContact for each contact point with per-point data

		// PhysX cannot resolve contacts between two kinematic actors
		if (physx::PxFilterObjectIsKinematic(attributes0) && physx::PxFilterObjectIsKinematic(attributes1))
			pairFlags &= ~physx::PxPairFlag::eSOLVE_CONTACT;

		return physx::PxFilterFlag::eDEFAULT; // Use default filtering behavior applying the above pairFlags
	}

	// =========================================================================================
	// contact_report_callback Methods Implementation 
	// =========================================================================================

	void contact_report_callback::onContact(
		const physx::PxContactPairHeader& pairHeader, // Actors involved in the contact. (hint: check ctrl+click to see struct definition)
		const physx::PxContactPair* pairs,            // Shapes that make the pair
		physx::PxU32 nbPairs)                         // How many pairs are there
	{
		PX_UNUSED(pairs);
		PX_UNUSED(nbPairs);

		physx::PxActor* actor1 = pairHeader.actors[0]; // Extracts the first actor involved in the contact
		physx::PxActor* actor2 = pairHeader.actors[1]; // Extracts the second actor involved in the contact

		PxContactPairPoint contacts[1];
		pairs->extractContacts(contacts, 1);
		PxVec3 normal = contacts[0].normal;

		if (normal.magnitude() != 1.0f)
			return;

		m_engine->notifyContact(actor1, actor2, { normal.x, normal.y, normal.z }); // Notify the physics engine about the contact event
	}

	void contact_report_callback::onConstraintBreak(physx::PxConstraintInfo* constraints, physx::PxU32 count)
	{
		// No implementation.
		PX_UNUSED(constraints);
		PX_UNUSED(count);
	}

	void contact_report_callback::onWake(physx::PxActor** actors, physx::PxU32 count)
	{
		// No implementation.
		PX_UNUSED(actors);
		PX_UNUSED(count);
	}

	void contact_report_callback::onSleep(physx::PxActor** actors, physx::PxU32 count)
	{
		// No implementation.
		PX_UNUSED(actors);
		PX_UNUSED(count);
	}

	void contact_report_callback::onTrigger(physx::PxTriggerPair* pairs, physx::PxU32 count)
	{
		PX_UNUSED(pairs);
		PX_UNUSED(count);

		// std::cout << "Trigger event detected." << std::endl;
		for (physx::PxU32 i = 0; i < count; ++i) {
			physx::PxTriggerPair& pair = pairs[i];
			//physx::PxActor* triggerActor = pair.triggerActor;
			//physx::PxActor* otherActor = pair.otherActor;

			if (pair.status & physx::PxPairFlag::eNOTIFY_TOUCH_FOUND) {
				m_engine->notifyTriggerEnter(pairs, count);
				// std::cout << "Trigger Enter Event." << std::endl;
			}
			else if (pair.status & physx::PxPairFlag::eNOTIFY_TOUCH_LOST) {
				m_engine->notifyTriggerExit(pairs, count);
				// std::cout << "Trigger Exit Event." << std::endl;
			}
			// std::cout << "Trigger Actor: " << triggerActor << ", Other Actor: " << otherActor << std::endl;
		}
	}

	void contact_report_callback::onAdvance(const physx::PxRigidBody* const*, const physx::PxTransform*, const physx::PxU32)
	{
		// No implementation.
	}

}
