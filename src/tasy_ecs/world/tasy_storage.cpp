#include "tasy_storage.hpp"

const tasy::storage::container &tasy::storage::acquire() const {
    return components;
}

tasy::storage::container &tasy::storage::acquire_mut() {
    flags |= flags_dirty;
    return components;
}

const tasy::storage::container &tasy::storage::acquire_auto() const {
    return acquire();
}

tasy::storage::container &tasy::storage::acquire_auto() {
    return acquire_mut();
}

std::size_t tasy::storage::size() const {
    return acquire().size();
}
