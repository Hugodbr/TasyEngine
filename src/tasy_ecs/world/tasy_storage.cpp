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

void tasy::storage::erase_raw(const container::key_t entity) {
    tasy::debugbreak_fail_if(component_size == invalid_component_size, "error: component size not set in call to erase_raw()");
    acquire_mut().erase_raw(entity, component_size);
}
bool tasy::storage::erase_raw_ok(const container::key_t entity) {
    tasy::debugbreak_fail_if(component_size == invalid_component_size, "error: component size not set in call to erase_raw_ok()");
    return acquire_mut().erase_raw_ok(entity, component_size);
}

bool tasy::storage::has(const container::key_t entity) const
{
    return components.contains((tasy::any_sparse_set::key_t) entity);
}

std::size_t tasy::storage::size() const {
    return acquire().size();
}
