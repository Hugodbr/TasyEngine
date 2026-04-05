#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/tasy_rendering_types.hpp>
#include <tasy_lua_component_registry.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>


namespace game_physics_updated {

    // Nuestro componente de juego personalizado
    struct tag_player {
        int player_id = 1;
    };

    tasy::entity ogre_ent;

    extern "C" {

        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the PHYSX game!");

            engine->create_physical_world();

            ogre_ent = engine->create_entity_with_transform();
            tasy::rigidbody_dynamic rbd;
            //engine->add_component<tasy::velocity>(ogre_ent);
            engine->add_component<tasy::rigidbody_dynamic>(ogre_ent, rbd);
            tasy::collider_box cb;
            cb.half_x = 5.0f;
            cb.half_y = 5.0f;
            cb.half_z = 5.0f;
            engine->add_component<tasy::collider_box>(ogre_ent, cb);
            
            auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
            pos.value().get().pos.y() = 20.0f;
            //auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
            //std::cout << "y= " << vel.value().get().linear.y() << std::endl;
            //auto ori = engine->find_component_ok<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, ogre_ent);
            //std::cout << "ori= " << ori.value().get().orientation.i << std::endl;

            tasy::entity ent2 = engine->create_entity_with_transform();
            tasy::rigidbody_static rbs;
            engine->add_component<tasy::rigidbody_static>(ent2, rbs);
            tasy::sensor_box cb2;
            cb2.half_x = 10.0f;
            cb2.half_y = 10.0f;
            cb2.half_z = 10.0f;
            engine->add_component<tasy::sensor_box>(ent2, cb2);
            tasy::collider_box cb3;
            cb3.half_x = 10.0f;
            cb3.half_y = 5.0f;
            cb3.half_z = 10.0f;
            engine->add_component<tasy::collider_box>(ent2, cb3);


        }

        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
            auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
            std::cout << "y= " << pos.value().get().pos.y() << std::endl;

            auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
            std::cout << "Vy= " << vel.value().get().linear.y() << std::endl;

        }

        __declspec(dllexport) void end_game(tasy::engine* engine) {
            (void)engine;
            tasy::log("Goodbye from the PHYSX game!");
        }

        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
            (void)engine;
        }

    }
}