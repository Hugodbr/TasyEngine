#include <tasy_world.hpp>

int main(void) {
    tasy::world world{};

    const auto e0 = world.allocate_entity();
    const auto e1 = world.allocate_entity();

    world.register_entity(e0);
    world.register_entity(e1);

    world.unregister_entity(e0);
    world.unregister_entity(e1);

    world.free_entity(e1);
    world.free_entity(e0);
    return 0;
}