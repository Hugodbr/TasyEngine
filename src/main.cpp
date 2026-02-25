#include "tasy_engine.hpp"
#include "engine_utils/tasy_ogre_entity_bridge.hpp"
#include <string>
#include <iostream>

int main() {
    tasy::engine engine{};
    engine.init();
    
    tasy::entity e = engine.create_entity();
    const tasy::component c_int = engine.register_component();
    const tasy::component c_float = engine.register_component();

    engine.add_component<int>(c_int, e, 5);
    engine.add_component<float>(c_float, e, 3.14f);

    engine.find_component<int>(c_int, e) = 10;
    engine.find_component<float>(c_float, e) = 6.28f;


    tasy::scene_id_t scene = engine.create_and_push_scene();

    tasy::entity sinbad_entity = engine.create_entity();
    tasy::create_and_attach_entity(engine,sinbad_entity,scene,"Sinbad.mesh");

    engine.erase_component<int>(c_int, e);
    engine.erase_component<tasy::node>(engine.node_component_id,sinbad_entity);
    tasy::debugbreak_fail_if(!engine.erase_component_ok<float>(c_float, e));

    while(engine.update()){}
    engine.cleanup();
}