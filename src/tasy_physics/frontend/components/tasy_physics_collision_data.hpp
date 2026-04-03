#pragma once

#include <vector>
#include <tasy_entity.hpp>


namespace tasy {

    enum ContactType {
        CONTACT,
        TRIGGER_ENTER,
        TRIGGER_EXIT
        // 
    };
    /**
     * Collision data stored in the collision component
     */
	struct collision_data {
        entity_id other_entity;
        ContactType contact_type;
        // more data
	};
    /**
     * Collision data component 
     * Physics system will fill this component data with information about collisions that happend to the entity that has it.
     */
	struct collision {
        std::vector<collision_data> data{};
	};
}