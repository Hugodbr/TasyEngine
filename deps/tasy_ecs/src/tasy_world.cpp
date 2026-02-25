#include "tasy_world.hpp"

tasy::entity tasy::world::allocate_entity() {
    return entities.allocate_identifier();
}
void tasy::world::register_entity(const entity id) {
    entities.register_identifier(id);
}
void tasy::world::unregister_entity(const entity id) {
    tasy::unimplemented_fail(
        "unimplemented error: world::unregister_entity() is not yet implemented. "
        "It needs to erase all components of the entity from their respective storages, "
        "and then unregister the entity identifier."
    );
    (void)id;
    // entities.unregister_identifier(id);
}
void tasy::world::free_entity(const entity id) {
    entities.free_identifier(id);
}

tasy::component tasy::world::allocate_component() {
    return components.allocate_identifier();
}
void tasy::world::register_component(const component id) {
    components.register_identifier(id);
    const auto stored = components.get_identifier_registered_expect(id);
    storages.insert(stored.read_index(), storage{});
}
void tasy::world::unregister_component(const component id) {
    const auto stored = components.get_identifier_registered_expect(id);
    storages.erase(stored.read_index());
    components.unregister_identifier(id);
}
void tasy::world::free_component(const component id) {
    components.free_identifier(id);
}

tasy::entity_id tasy::world::get_registered_entity(const entity id) const {
    return entities.get_identifier_registered_expect(id);
}
