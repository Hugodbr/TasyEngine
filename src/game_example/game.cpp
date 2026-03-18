#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/tasy_rendering_types.hpp>
#include <tasy_lua_component_registry.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>


namespace game_physics_updated {
    extern "C" {
        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the game!");
            auto scene = engine->create_and_push_scene();

            auto camera_ent = engine->create_entity_with_transform();
            engine->add_component<tasy::camera>(camera_ent, scene);

            auto light_ent = engine->create_entity();
            engine->add_component<tasy::light>(light_ent, scene, tasy::light::types::LT_POINT, 1000.0f);

            auto ogre_ent = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(ogre_ent, scene, "Sinbad.mesh");

            //MOVING OGRE
            auto& ogre_scale = engine->find_component<tasy::scale>(engine->get_engine_cmp_id(tasy::ecs::SCALE_CMP_ID), ogre_ent);
            ogre_scale.scale = tasy::vec3_f32{ 100, 100, 100 };
            auto& ogre_pos = engine->find_component<tasy::position>(engine->get_engine_cmp_id(tasy::ecs::POSITION_CMP_ID), ogre_ent);
            ogre_pos.pos = tasy::vec3_f32{ 0, 0, -500 };

            //MOVING CAMERA
            auto& cam_pos = engine->find_component<tasy::position>(engine->get_engine_cmp_id(tasy::ecs::POSITION_CMP_ID), camera_ent);
            cam_pos.pos = tasy::vec3_f32{ -300, 300, 300 };
            engine->look_towards_point(camera_ent, tasy::vec3_f32{ 0, 0, -500 }, tasy::vec3_f32{ 0, 1, 0 });
        }
        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
            //tasy::log("Hello from the game update!");
        }
        __declspec(dllexport) void end_game(tasy::engine* engine) {
            (void)engine;
            tasy::log("Goodbye from the game!");
        }
        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
            (void)engine;
        }
	}
}