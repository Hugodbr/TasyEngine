#include "tasy_storage.hpp"

const tasy::storage::container &tasy::storage::acquire() const {
    return components;
}

tasy::storage::container &tasy::storage::acquire_mut() {
    flags |= flags_dirty;
    return components;
}

void tasy::storage::destroy_raw() {
    flags = flags::flags_none;
    acquire_mut().destroy_unchecked();
}

bool tasy::storage::has(const container::key_t entity) const
{
    return components.contains((tasy::any_sparse_set::key_t) entity);
}

std::size_t tasy::storage::size() const {
    return acquire().size();
}
