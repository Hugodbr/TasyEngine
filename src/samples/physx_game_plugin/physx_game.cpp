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
    tasy::entity cam;

    void init_prueba_fisicas_inicial(tasy::engine* engine)
    {
        engine->create_physical_world();

        //This is a box that falls
        //cam= engine->create_entity_with_transform();
        //engine->add_component<tasy::camera>(ecs::came)


        //This is a box that falls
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
        pos.value().get().pos.x() = 1.0f;
        //auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
        //std::cout << "y= " << vel.value().get().linear.y() << std::endl;
        //auto ori = engine->find_component_ok<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, ogre_ent);
        //std::cout << "ori= " << ori.value().get().orientation.i << std::endl;

        //This is a static box
        tasy::entity ent2 = engine->create_entity_with_transform();
        tasy::rigidbody_static rbs;
        engine->add_component<tasy::rigidbody_static>(ent2, rbs);

        /*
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
        */

        //tasy::sensor_box cb2;
        //cb2.half_x = 10.0f;
        //cb2.half_y = 10.0f;
        //cb2.half_z = 10.0f;
        //engine->add_component<tasy::sensor_box>(ent2, cb2);
        tasy::collider_sphere cb3;
        cb3.radius = 5.0f;
        engine->add_component<tasy::collider_sphere>(ent2, cb3);
    }

    void update_prueba_fisicas_inicial(tasy::engine* engine)
    {
        auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);

        std::cout << "y= " << pos.value().get().pos.y() << std::endl;

        auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
        std::cout << "Vy= " << vel.value().get().linear.y() << std::endl;

        auto& p = pos.value().get().pos;
        //std::cout << "y= " << pos.value().get().pos.y() << std::endl;

        // RAYCAST (hacia abajo)
        tasy::entity hitEntity;
        float hitDistance = 0.0f;
        tasy::vec3<float> origin = p;
        tasy::vec3<float> dir = { 0.0f, -1.0f, 0.0f };

        bool hit = engine->check_raycast(origin, dir, 100.0f, hitEntity, hitDistance);

        if (hit) 
        {
            //std::cout << "[RAYCAST] Hit entity: " << hitEntity << " distance: " << hitDistance << std::endl;
        }

        // BOX OVERLAP
        std::vector<tasy::entity> overlaps;

        tasy::vec3<float> halfSide = {5.0f, 5.0f, 5.0f};

        bool overlap = engine->check_box_overlap(p, halfSide, overlaps);

        if (overlap) {
            //std::cout << "[/*OVERLAP*/] Entities inside:\n";

            for (auto e : overlaps) {

                // Con esto no te detectas a ti mismo
                if (e == ogre_ent) continue;

                std::cout << " Entity: " << e << std::endl;
            }
        }
    }

    //void prueba_fisicas(tasy::engine* engine) {
    //    tasy::entity cube1 = engine->create_entity_with_transform();
    //    engine->add_component<tasy::rendering_entity>(cube1, "cube.mesh");

    //    cam = engine->create_entity_with_transform();
    //    engine->add_component<tasy::camera>(cam);
    //    engine->set_as_main_camera(cam);
    //    engine->look_towards_entity(cam, cube1, tasy::vec3_f32{ 0, 1, 0 });

    //    tasy::entity cube2 = engine->create_entity_with_transform();
    //    engine->add_component<tasy::rendering_entity>(cube2, "cube.mesh");
    //    engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, cube2).pos.x() = 10;

    //    tasy::entity cube3 = engine->create_entity_with_transform();
    //    engine->add_component<tasy::rendering_entity>(cube3, "cube.mesh");
    //    engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, cube3).pos.y() = 10;

    //    tasy::entity cube4 = engine->create_entity_with_transform();
    //    engine->add_component<tasy::rendering_entity>(cube4, "cube.mesh");
    //    engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, cube4).pos.z() = 10;

    //    engine->add_component<tasy::light>(engine->create_entity(), tasy::light::types::LT_DIRECTIONAL, tasy::vec3_f32{ 0, 0, 0 }, 2000.0f);
    //}

    extern "C" {

        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the PHYSX game!");

            init_prueba_fisicas_inicial(engine);
        }

        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;

            update_prueba_fisicas_inicial(engine);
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