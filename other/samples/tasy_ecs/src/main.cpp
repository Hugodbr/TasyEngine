#include <tasy_world.hpp>

int main(void) {
    tasy::world world{};

    const auto e0 = world.allocate_entity();
    const auto e1 = world.allocate_entity();

    world.register_entity(e0);
    world.register_entity(e1);

    const auto external_e0 = tasy::make_identifier_from_external<tasy::entity_id>(6);
    const auto external_e1 = tasy::make_identifier_from_external<tasy::entity_id>(5);
    const auto external_e3 = tasy::make_identifier_from_external<tasy::entity_id>(7);

    world.register_entity(external_e0);
    world.register_entity(external_e1);
    world.register_entity(external_e3);

    world.unregister_entity(external_e3);
    world.unregister_entity(external_e1);
    world.unregister_entity(external_e0);

    world.unregister_entity(e1);
    world.unregister_entity(e0);

    world.free_entity(e1);
    world.free_entity(e0);
    return 0;
}