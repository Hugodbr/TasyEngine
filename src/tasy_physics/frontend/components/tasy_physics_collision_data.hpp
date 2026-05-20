#pragma once

#include <array>
#include <tasy_entity.hpp>
#include <tasy_inplace_vector.hpp>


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
        vec3_f32 normal;
        // more data
	};
    /**
     * Collision data component 
     * Physics system will fill this component data with information about collisions that happend to the entity that has it.
     */
	struct collision {
        static constexpr size_t MAX_CAPACITY = 50;
        tasy::inplace_vector<tasy::collision_data, MAX_CAPACITY> data;
	};

    inline constexpr collision make_collision_default() {
        return collision{
            .data = {}
        };
    }
}