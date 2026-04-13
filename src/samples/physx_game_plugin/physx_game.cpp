#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>

#include "sample_angry_balls.hpp"
#include "sample_skyvengers.hpp"

#include <string>


// HOLLAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA
// DEScomenta esta linea de ABAJO que quieres probar

// 1) Juego
//#define SKY
#define ANGRY

// 2) Tipo de físicas
//#define KINEMATIC_VELOCITY
//#define KINEMATIC_ACCELERATION
#define DYNAMIC_FORCES // SOLO ANGRY
//#define DYNAMIC_VELOCITY // SOLO ANGRY

// 3) Tipo de camera (default es static)
//#define THIRD_PERSON_CAMERA 

namespace game_physics_updated {

    // Nuestro componente de juego personalizado
    struct tag_player {
        int player_id = 1;
    };
    struct tag_camera {};

    // Variables globales
    tasy::component tag_player_id;
    tasy::component tag_camera_id;

    // If you are reading this, and you are trying to create another camera you will be as good as dead if you continue the same path you were walking
    // its a joke ;-; 
    // Just use this one
    // _/\_
    tasy::entity THE_CAMERA;

#pragma region utilities
    void create_axis(tasy::engine* engine) {
        for (int i = 0; i < 4; ++i) {
            auto ent = engine->create_entity();
            engine->add_component<tasy::rendering_entity>(ent, "cube.mesh");
            tasy::vec3_f32 my_vec{ (i == 0) * 1.5f, (i == 1) * 1.5f, (i == 2) * 1.5f };
            engine->add_component<tasy::position>(ent, my_vec);
            engine->add_component<tasy::scale>(ent, tasy::vec3_f32{ 1.0f,1.0f,1.0f });
        }
    }

    void update_third_person_camera(tasy::engine* engine)
    {
        // Posicion
        tasy::position& player_pos_cmp = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, sky::player);

        tasy::vec3_f32 player_pos = player_pos_cmp.pos;

        // Forward del player 
        auto& player_ori = engine->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, sky::player);

        // Convertimos orientacion a forward (siendo el frontal -z)
        tasy::versor_f32 q = tasy::versor_f32::from(player_ori.ori);
        tasy::vec3_f32 forward = versor_rotate(q, { 0, 0, -1 });

        // Parametros de camara
        float distance = 10.0f;
        float height = 5.0f;

        // Camera Position
        tasy::vec3_f32 cam_pos =
            player_pos                       //X
            + tasy::vec3_f32{ 0, height, 0 } //Y
        - forward * distance;            //Z

        // Apply Camera Position
        auto& cam_pos_cmp = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA);

        cam_pos_cmp.pos = cam_pos;

        // Look at player
        engine->look_towards_point(
            THE_CAMERA,
            player_pos,
            tasy::vec3_f32{ 0, 1, 0 }
        );
    }
#pragma endregion utilities


    extern "C" {

        __declspec(dllexport) void init_game(tasy::engine* engine) 
        {
            tasy::log("Hello from the PHYSX game!");

            // NO HAY QUE TOCAR NADA AQUI
#if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
    #if defined(ANGRY)
            angry::kinematic::init(engine);
    #elif defined(SKY)
            sky::kinematic::init(engine);
    #endif
#elif defined(DYNAMIC_FORCES) || defined(DYNAMIC_VELOCITY)
    #if defined(ANGRY)
            angry::dynamic::init(engine);
    #elif defined(SKY)
            sky::dynamic::init(engine);
    #endif
#endif

            
            //CREATE CAMARA
            engine->add_component<tasy::camera>(THE_CAMERA = engine->create_entity_with_transform());

            auto& cam_d = engine->find_component<tasy::camera>(tasy::ecs::CAMERA_CMP_ID, THE_CAMERA);
            cam_d.fov = 45.0f;

            float point = 5.0f;
            engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
            engine->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
            engine->set_as_main_camera(THE_CAMERA);

            //==============================================================================================
            //CREATE LIGHT
            engine->add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);

            //engine->set_sky_dome("assets/2D/towers.jpg", 10, 1);
            //engine->look_towards_direction(THE_CAMERA, { 1,1,1 });
            engine->set_sky_plane("assets/2D/towers.jpg", 1000, 1.0f, 1000, 1.0f, true, 100, 100);
        }

        __declspec(dllexport) void update_game(tasy::engine* engine) 
        {
            // NO HAY QUE TOCAR NADA AQUI
#if defined(ANGRY)
    #if defined(KINEMATIC_VELOCITY)
                angry::kinematic::velocity::update_input(engine);
    #elif defined(KINEMATIC_ACCELERATION)
                angry::kinematic::acceleration::update_input(engine);
    #elif defined(DYNAMIC_FORCES)
                angry::dynamic::forces::update_input(engine);
    #elif defined(DYNAMIC_VELOCITY)
                angry::dynamic::velocity::update_input(engine);
    #endif
#elif defined(SKY)
    #if defined(KINEMATIC_VELOCITY)
                sky::kinematic::velocity::update_input(engine);
    #elif defined(KINEMATIC_ACCELERATION)
                sky::kinematic::acceleration::update_input(engine);
    #elif defined(DYNAMIC_FORCES)
                sky::dynamic::forces::update_input(engine);
    #elif defined(DYNAMIC_VELOCITY)
                sky::dynamic::velocity::update_input(engine);
    #endif
#endif


#if defined(THIRD_PERSON_CAMERA)
            update_third_person_camera(engine);
#endif
            (void)engine;
        }

        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) 
        {
            // NO HAY QUE TOCAR NADA AQUI
#if defined(ANGRY)
    #if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
                angry::kinematic::fixed_update(engine);
    #elif defined(DYNAMIC_FORCES) || defined(DYNAMIC_VELOCITY)
                angry::dynamic::fixed_update(engine);
    #endif
#elif defined(SKY)
    #if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
                sky::kinematic::fixed_update(engine);
    #elif defined(DYNAMIC_FORCES)
                sky::dynamic::forces::fixed_update(engine);
    #elif  defined(DYNAMIC_VELOCITY)
                sky::dynamic::velocity::fixed_update(engine);
    #endif
#endif


            (void)engine;
        }

        __declspec(dllexport) void end_game(tasy::engine* engine)
        {
            (void)engine;
            tasy::log("Goodbye from the PHYSX game!");
        }
    }
}
