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
        (void)engine;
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