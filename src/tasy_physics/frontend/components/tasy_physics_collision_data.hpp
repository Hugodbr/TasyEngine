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
        entity this_entity;
        entity other_entity;
        ContactType contact_type;
        // more data
	};
    /**
     * Collision data component 
     * Physics system will fill this component data with information about collisions that happend to the entity that has it.
     */
	struct collision {
        static constexpr size_t MAX_CAPACITY = 10;
        size_t count;
        std::array<collision_data, MAX_CAPACITY> data;
	};

    inline constexpr collision make_collision_default() {
        return collision{
            .count = 0,
            .data = {}
        };
    }
}