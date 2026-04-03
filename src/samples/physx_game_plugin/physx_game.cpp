#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>

namespace game {
    static tasy::entity entity_id;
    struct tag_player {
        ~tag_player() {
            tasy::log("Player destroyed!");
        }
    };
    static void init_rendering_physics_game(tasy::engine* engine) {
        (void*)engine;

        tasy::entity camera_ent;
        tasy::entity ogre_ent;
        
        camera_ent = engine->create_entity_with_transform();
        engine->add_component<tasy::camera>(camera_ent);

        auto light_ent = engine->create_entity();
        engine->add_component<tasy::light>(light_ent, tasy::light::types::LT_POINT, tasy::vec3_f32{ 0.35f, 0.35f, 0.55f }, 1000.0f);

        ogre_ent = engine->create_entity_with_transform();
        engine->add_component<tasy::rendering_entity>(ogre_ent, "Sinbad.mesh");

        //MOVING OGRE
        auto& ogre_scale = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ogre_ent);
        ogre_scale.scale = tasy::vec3_f32{ 100, 100, 100 };
        auto& ogre_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        ogre_pos.pos = tasy::vec3_f32{ 0, 0, -500 };

        //MOVING CAMERA
        auto& cam_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, camera_ent);
        cam_pos.pos = tasy::vec3_f32{ -300, 300, 300 };
        engine->set_as_main_camera(camera_ent);
    }

    extern "C" {
        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the PHYSX GAME!");
            init_rendering_physics_game(engine);
        }
        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
            //engine->find_component();
            //tasy::log("Hello from the game update!");

        }
        __declspec(dllexport) void end_game(tasy::engine* engine) {
            tasy::log("Goodbye from the game!");
            engine->erase_entity(entity_id);
            //engine->erase_component<tasy::node>(engine->node_component_id, sinbad_entity);
        }
        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
            (void)engine;
        }
    }
}