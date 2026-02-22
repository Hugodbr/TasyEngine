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

tasy::component tasy::world::allocate_component() {
    return components.allocate_identifier();
}
void tasy::world::register_component(const component id) {
    components.register_identifier(id);
    const auto [identifier, registered] = components.is_registered(id);
    tasy::debugbreak_fail_unless(registered, "fatal error: component identifier returned by allocate_component() is not registered after registration.");
    storages.insert(identifier.get().read_index(), storage{});
}
void tasy::world::unregister_component(const component id) {
    const auto [identifier, registered] = components.is_registered(id);
    tasy::debugbreak_fail_unless(registered, "error: component identifier is not registered.");
    storages.erase(identifier.get().read_index());
    components.unregister_identifier(id);
}
void tasy::world::free_component(const component id) {
    components.free_identifier(id);
}
