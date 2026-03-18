#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/components/tasy_node.hpp>
//#include <backend/tasy_rendering_types.hpp>
// #include <frontend/tasy_rendering_frontend.hpp>
//#include <tasy_lua_binder.hpp>

#include <string>

namespace game {
    static tasy::entity entity_id;
    struct tag_player {
        ~tag_player() {
            tasy::log("Player destroyed!");
        }
    };
    extern "C" {
        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the PHYSX GAME!");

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