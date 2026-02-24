#include "tasy_engine.hpp"
#include <iostream>

int main() {
    tasy::Engine engine{};
    engine.init();
    while(engine.update()){}
    engine.cleanup();
    /*
    tasy::Engine();
    // tasy::pla
    tasy::rendering_backend_ogre backend{};
    TasyAudio audio{};
    audio.init();

    backend.init_ogre();
    auto scene = backend.push_back_scene();

    auto camera_node = backend.create_node(scene);
    auto camera = backend.create_camera(camera_node, scene);
    backend.set_as_main_camera(camera, scene);
    
    auto light_node = backend.create_node(scene);
    backend.create_light(light_node, scene);
    backend.translate_node(tasy::vec3{0.0, 500.0, 0.0}, light_node, scene);
    
    auto node = backend.create_node(scene);
    backend.createEntity(node, scene, "Sinbad.mesh");
    backend.translate_node(tasy::vec3{0.0, 0.0, -500.0}, node, scene);
    backend.scale_node(tasy::vec3{20.0, 20.0, 20.0}, node, scene);

    backend.translate_node(tasy::vec3{-150.0, 150.0, 150.0}, camera_node, scene);
    backend.node_look_at(tasy::vec3{0.0, 0.0, 0.0}, camera_node, scene);
    
    while (backend.update()) {

    }
    backend.end_ogre();


    audio.close();
    */
    }