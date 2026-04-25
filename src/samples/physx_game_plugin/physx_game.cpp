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
    void create_axis() {
        tasy::engine& engine = tasy::engine::get_engine();

        for (int i = 0; i < 4; ++i) {
            auto ent = engine.create_entity();
            engine.add_component_bundle_rendering_entity_aabb(ent, {"cube.mesh"});
            tasy::vec3_f32 my_vec{ (i == 0) * 1.5f, (i == 1) * 1.5f, (i == 2) * 1.5f };
            engine.emplace_component<tasy::position>(ent, my_vec);
            engine.emplace_component<tasy::scale>(ent, tasy::vec3_f32{ 1.0f,1.0f,1.0f });
        }
    }

    void update_third_person_camera()
    {
        tasy::engine& engine = tasy::engine::get_engine();

        // Posicion
        tasy::position& player_pos_cmp = engine.find_component<tasy::position>(sky::player);

        tasy::vec3_f32 player_pos = player_pos_cmp.pos;

        // Forward del player 
        auto& player_ori = engine.find_component<tasy::orientation>(sky::player);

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
        auto& cam_pos_cmp = engine.find_component<tasy::position>(THE_CAMERA);

        cam_pos_cmp.pos = cam_pos;

        // Look at player
        engine.look_towards_point(
            THE_CAMERA,
            player_pos,
            tasy::vec3_f32{ 0, 1, 0 }
        );
    }
#pragma endregion utilities


    extern "C" {

        __declspec(dllexport) void init_game() 
        {
            tasy::engine& engine = tasy::engine::get_engine();

            tasy::log("Hello from the PHYSX game!");

            // NO HAY QUE TOCAR NADA AQUI
#if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
    #if defined(ANGRY)
            angry::kinematic::init();
    #elif defined(SKY)
            sky::kinematic::init();
    #endif
#elif defined(DYNAMIC_FORCES) || defined(DYNAMIC_VELOCITY)
    #if defined(ANGRY)
            angry::dynamic::init();
    #elif defined(SKY)
            sky::dynamic::init();
    #endif
#endif

            
            //CREATE CAMARA
            THE_CAMERA = engine.create_entity();
            engine.add_component_bundle_transform(
                THE_CAMERA,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            auto [cam, node] = engine.add_component_bundle_camera(THE_CAMERA, {45.0f, 0.1f, 1000.0f});

            auto& cam_d = engine.find_component<tasy::camera>(THE_CAMERA);
            cam_d.fov = 45.0f;

            float point = 5.0f;
            engine.find_component<tasy::position>(THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
            engine.look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
            engine.set_as_main_camera(THE_CAMERA);

            //==============================================================================================
            //CREATE LIGHT
            engine.add_component_light(THE_CAMERA, {tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f, tasy::light::LT_POINT}, node);

            //engine.set_sky_dome("assets/2D/towers.jpg", 10, 1);
            //engine.look_towards_direction(THE_CAMERA, { 1,1,1 });
            engine.set_sky_plane("assets/2D/towers.jpg", 1000, 1.0f, 1000, 1.0f, true, 100, 100);
        }

        __declspec(dllexport) void update_game() 
        {
            // NO HAY QUE TOCAR NADA AQUI
#if defined(ANGRY)
    #if defined(KINEMATIC_VELOCITY)
                angry::kinematic::velocity::update_input();
    #elif defined(KINEMATIC_ACCELERATION)
                angry::kinematic::acceleration::update_input();
    #elif defined(DYNAMIC_FORCES)
                angry::dynamic::forces::update_input();
    #elif defined(DYNAMIC_VELOCITY)
                angry::dynamic::velocity::update_input();
    #endif
#elif defined(SKY)
    #if defined(KINEMATIC_VELOCITY)
                sky::kinematic::velocity::update_input();
    #elif defined(KINEMATIC_ACCELERATION)
                sky::kinematic::acceleration::update_input();
    #elif defined(DYNAMIC_FORCES)
                sky::dynamic::forces::update_input();
    #elif defined(DYNAMIC_VELOCITY)
                sky::dynamic::velocity::update_input();
    #endif
#endif



        }

        __declspec(dllexport) void fixed_update_game() 
        {
            // NO HAY QUE TOCAR NADA AQUI
#if defined(ANGRY)
    #if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
                angry::kinematic::fixed_update();
    #elif defined(DYNAMIC_FORCES) || defined(DYNAMIC_VELOCITY)
                angry::dynamic::fixed_update();
    #endif
#elif defined(SKY)
    #if defined(KINEMATIC_VELOCITY) || defined(KINEMATIC_ACCELERATION)
                sky::kinematic::fixed_update();
    #elif defined(DYNAMIC_FORCES)
                sky::dynamic::forces::fixed_update();
    #elif  defined(DYNAMIC_VELOCITY)
                sky::dynamic::velocity::fixed_update();
    #endif
#endif
#if defined(THIRD_PERSON_CAMERA)
                update_third_person_camera();
#endif
        }

        __declspec(dllexport) void end_game()
        {
            tasy::log("Goodbye from the PHYSX game!");
        }
    }
}
