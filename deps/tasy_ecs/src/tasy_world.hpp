#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <tasy_sparse_set.hpp>
#include "tasy_storage.hpp"

namespace tasy {
    struct world {
        sparse_set<storage> storages{};
    };
}

#endif
