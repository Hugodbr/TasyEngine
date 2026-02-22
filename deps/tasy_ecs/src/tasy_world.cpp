#include "tasy_world.hpp"

tasy::entity tasy::world::allocate_entity() {
    return entities.allocate_identifier();
}

void tasy::world::register_entity(const entity id) {
    entities.register_identifier(id);
}

void tasy::world::unregister_entity(const entity id) {
    entities.unregister_identifier(id);
}

void tasy::world::free_entity(const entity id) {
    entities.free_identifier(id);
}
