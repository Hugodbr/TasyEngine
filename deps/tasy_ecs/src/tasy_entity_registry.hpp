#ifndef TASY_ENTITY_REGISTRY_HPP
#define TASY_ENTITY_REGISTRY_HPP

#include <tasy_identifier_allocator.hpp>
#include "tasy_entity.hpp"

namespace tasy {
    struct entity_registry {
        identifier_allocator<entity_id> allocator{};

        entity allocate_entity();
        void register_entity(const entity id);
        void unregister_entity(const entity id);
        void free_entity(const entity id);
    };
}

#endif
