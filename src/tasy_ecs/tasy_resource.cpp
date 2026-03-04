#include "tasy_resource.hpp"

void tasy::resource_storage::erase(const resource resource_id) {
    const bool erased = erase_ok(resource_id);
    tasy::debugbreak_fail_unless(erased, "error: resource with the given id does not exist");
}

bool tasy::resource_storage::erase_ok(const resource resource_id) {
    return resources.erase(resource_id) > 0;
}
