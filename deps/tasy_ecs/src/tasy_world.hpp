#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <tasy_sparse_set.hpp>
#include "tasy_entity_registry.hpp"
#include "tasy_storage.hpp"

namespace tasy {
    struct world {
        sparse_set<storage> storages{};
        entity_registry entities{};

        entity allocate_entity();
        void register_entity(const entity id);
        void unregister_entity(const entity id);
        void free_entity(const entity id);
    };
}

#endif
