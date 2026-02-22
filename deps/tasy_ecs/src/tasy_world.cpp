#include "tasy_world.hpp"

tasy::entity tasy::world::allocate_entity() {
    return entities.allocate_entity();
}

void tasy::world::register_entity(const entity id) {
    entities.register_entity(id);
}

void tasy::world::unregister_entity(const entity id) {
    entities.unregister_entity(id);
}

void tasy::world::free_entity(const entity id) {
    entities.free_entity(id);
}
