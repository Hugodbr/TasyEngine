#include "tasy_engine.hpp"
#include "engine_utils/tasy_ogre_entity_bridge.hpp"
#include <string>
#include <iostream>

/**
 * Este main es solo un ejemplo. El real debería contener solo:
    * tasy::engine engine{};
    * engine.init();
    * while(engine.update());
    * engine.cleanup();
 */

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

    const auto view = engine.engine_world.iter<const int&, const float&>(c_int, c_float);
    // auto view = engine.engine_world.iter_leading<const int, const float>(c_int, c_float);
    for (const auto [entity, i, f] : view) {
        std::cout << "entity: " << entity << "\n";
        std::cout << "\tint component: " << i << "\n";
        std::cout << "\tfloat component: " << f << "\n";
    }
    tasy::scene_id_t scene = engine.create_and_push_scene();

    tasy::node_id_t camera_node;
    tasy::camera_id_t main_camera = engine.engine_rendering.create_camera(camera_node = engine.engine_rendering.create_node(scene));
    engine.engine_rendering.set_as_main_camera(main_camera);

    tasy::node_id_t light_node;
    tasy::light_id_t my_light = engine.engine_rendering.create_light(light_node = engine.engine_rendering.create_node(scene));
    (void)my_light;

    tasy::entity sinbad_entity = engine.create_entity();
    tasy::create_and_attach_entity(engine,sinbad_entity,scene,"Sinbad.mesh");

    tasy::node sinbad_node = engine.find_component<tasy::node>(engine.node_component_id,sinbad_entity);
    engine.engine_rendering.set_node_position(tasy::vec3(0,0,-500),sinbad_node.node_id);
    engine.engine_rendering.scale_node(tasy::vec3(100,100,100),sinbad_node.node_id);

    engine.engine_rendering.set_node_position(tasy::vec3(-300,300,300),camera_node);
    engine.engine_rendering.node_look_at(tasy::vec3(0,0,-500),camera_node);

    engine.erase_component<int>(c_int, e);
    tasy::debugbreak_fail_if(!engine.erase_component_ok<float>(c_float, e));

    while(engine.update()){}
    engine.erase_component<tasy::node>(engine.node_component_id,sinbad_entity);

    engine.cleanup();
}