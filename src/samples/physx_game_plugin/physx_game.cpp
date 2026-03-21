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
        //const auto scene = engine.create_and_push_scene();
        //const auto camera_entity = engine.create_entity_with_transform();
        //const auto light_entity = engine.create_entity_with_transform();
        //const auto ogre_entity = engine.create_entity_with_transform();

        //engine.add_component<tasy::camera>(camera_entity, scene);
        //engine.add_component<tasy::light>(light_entity, scene);
        //engine.add_component<tasy::rendering_entity>(ogre_entity, "Sinbad.mesh");

        //// static const auto camera_cmp_id = engine.get_engine_cmp_id(tasy::ecs::CAMERA_CMP_ID);
        //// static const auto light_cmp_id = engine.get_engine_cmp_id(tasy::ecs::LIGHT_CMP_ID);
        //// static const auto node_cmp_id = engine.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID);
        //// static const auto rendering_entity_cmp_id = engine.get_engine_cmp_id(tasy::ecs::ENTITY_CMP_ID);
        //static const auto position_cmp_id = engine.get_engine_cmp_id(tasy::ecs::POSITION_CMP_ID);
        //static const auto orientation_cmp_id = engine.get_engine_cmp_id(tasy::ecs::ORIENTATION_CMP_ID);
        //static const auto scale_cmp_id = engine.get_engine_cmp_id(tasy::ecs::SCALE_CMP_ID);

        //auto& ogre_scale = engine.find_component<tasy::scale>(scale_cmp_id, ogre_entity);
        //ogre_scale.scale = { 100.0f, 100.0f, 100.0f };
        //auto& ogre_position = engine.find_component<tasy::position>(position_cmp_id, ogre_entity);
        //ogre_position.pos = { 0.0f, 0.0f, -500.0f };

        //auto& camera_position = engine.find_component<tasy::position>(position_cmp_id, camera_entity);
        //camera_position.pos = { -300.0f, 300.0f, 300.0f };
        //auto& camera_orientation = engine.find_component<tasy::orientation>(orientation_cmp_id, camera_entity);
        //camera_orientation.orientation = tasy::quaternion_look_z_up<float>(
        //    ogre_position.pos - camera_position.pos,
        //    tasy::vec3_f32{ 0.0f, 1.0f, 0.0f }
        //);

        auto scene = engine->create_and_push_scene();


        //auto camera_ent = engine->create_entity_with_transform();
        //engine->add_component<tasy::camera>(camera_ent, scene);

        auto physical_ent = engine->create_entity();
        engine->add_component<tasy::rigidbody_static>(physical_ent);
        engine->add_component<tasy::collider_box>(physical_ent);
        tasy::collider_box cmp = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, physical_ent);

        if (engine->has_component(physical_ent, tasy::ecs::ACTOR_CMP_ID)) {
            std::cout << "has actor " << std::endl;
        }
        if (engine->has_component(physical_ent, tasy::ecs::RB_STATIC_CMP_ID)) {
            std::cout << "has RB ST  " << std::endl;
        }
        if (engine->has_component(physical_ent, tasy::ecs::BOX_COLLIDER_CMP_ID)) {
            std::cout << "has box collider " << std::endl;
        }

        //auto light_ent = engine->create_entity();
        //engine->add_component<tasy::light>(light_ent, scene, tasy::light::types::LT_POINT, 1000.0f);

        //auto ogre_ent = engine->create_entity_with_transform();
        //engine->add_component<tasy::rendering_entity>(ogre_ent, scene, "Sinbad.mesh");

        ////MOVING OGRE
        //auto& ogre_scale = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ogre_ent);
        //ogre_scale.scale = tasy::vec3_f32{ 100, 100, 100 };
        //auto& ogre_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        //ogre_pos.pos = tasy::vec3_f32{ 0, 0, -500 };

        ////MOVING CAMERA
        //auto& cam_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, camera_ent);
        //cam_pos.pos = tasy::vec3_f32{ -300, 300, 300 };
        //engine->look_towards_point(camera_ent, tasy::vec3_f32{ 0, 0, -500 }, tasy::vec3_f32{ 0, 1, 0 });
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