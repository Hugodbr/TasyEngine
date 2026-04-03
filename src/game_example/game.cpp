#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/tasy_rendering_types.hpp>
#include <tasy_lua_component_registry.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>


namespace game_physics_updated {

    tasy::entity spk_ent;

    void prueba_Audio(tasy::engine* engine) {

        tasy::log("____________________Pruebas de audio_______________________");
        (void)engine;
        

        //Le ponemos los diferentes componentes que debe tener
        //primero el que indica el resource
        //El core se añade automaticamente y se carga el sonido automaticamente justo despues

        //Supuestamente con esto hace el resto de cosas solo
        tasy::speaker spk("sound.wav"); // Construimos primero el objeto
        engine->add_component<tasy::speaker>
            (spk_ent, spk);

    }


    // Nuestro componente de juego personalizado
    struct tag_player {
        int player_id = 1;
    };
    tasy::entity camera_ent;
	tasy::entity ogre_ent;
    tasy::entity image_ent;
    extern "C" {
        __declspec(dllexport) void init_game(tasy::engine* engine) {
            tasy::log("Hello from the game!");

            // LUA -----------
            // 1. REGISTRAMOS NUESTRO COMPONENTE DE JUEGO (le enseñamos a la maquina de lua como es tag_player)
            engine->lua_state.new_usertype<tag_player>("TagPlayer",
                sol::constructors<tag_player()>(),
                "player_id", &tag_player::player_id
            );

            // Pedimos un ID al motor para nuestro componente custom
            tasy::component cmp_id = engine->register_component();

            // Lo registramos pasándole la Lambda con las instrucciones exactas
            // (para un tasy node de ogre las instrucciones serán diferentes)
            engine->lua_component_registry->register_component_type<tag_player>("tag_player",
                [engine, cmp_id](tasy::entity ent, tag_player data) {
                    // Llamamos al motor con el ID, la entidad y el dato
                    engine->add_component<tag_player>(cmp_id, ent, data);
                }
            );

            // 2. CARGAMOS EL NIVEL DE PRUEBA
            try {
                tasy::log("Cargando nivel_1.lua...");
                // Ejecutamos el script y recogemos la tabla
                sol::table nivel_data = engine->lua_state.script_file("../../src/game_example/assets/nivel_1.lua"); // de momento lo dejo asi, la ruta es un poco guarra pero es para probar...

                // Recorremos la tabla creando las entidades
                for (auto& pair : nivel_data) {
                    sol::table entity_data = pair.second.as<sol::table>();
                    sol::table components_lua = entity_data["components"];

                    tasy::entity nueva_entidad = engine->create_entity();

                    // Inyectamos los componentes usando la f�brica
                    engine->lua_component_registry->parse_lua_components(components_lua, nueva_entidad);

                    tasy::log("Entidad cargada desde Lua con exito.");
                }
            }
            catch (const sol::error& e) {
                tasy::log("ERROR LUA: " + std::string(e.what()));
            }
            // -----------

            // RENDERING
            //auto scene = engine->create_and_push_scene();


            //UI-----------------------------------------------------------------------------
            const tasy::panel pan = engine->add_new_panel(true);
            image_ent = engine->create_entity();
            engine->add_component<tasy::image2d>(image_ent, pan, "assets/2D/stone_bricks.png", tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{0.10f,0.10f}, true, true);
            
            auto button_ent = engine->create_entity();
            engine->add_component<tasy::button>(button_ent, pan, "spotlight_image.png",  "spheremap.png", "ogrelogo-small.jpg", tasy::vec2_f32{ 0.0f,0.75f }, tasy::vec2_f32{ 0.25f,0.25f }, true, false);
            
            /*
            const tasy::panel pan2 = engine->add_new_panel(true);
            auto image_ent2 = engine->create_entity();
            engine->add_component<tasy::image2d>(image_ent2, pan2, "1d_debug.png", tasy::vec2_f32{ 0.5f,0.5f }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);

            auto button_ent2 = engine->create_entity();
            engine->add_component<tasy::button>(button_ent2, pan2, "spotlight_image.png", "spheremap.png", "ogrelogo-small.jpg", tasy::vec2_f32{ 0.75f,0.75f }, tasy::vec2_f32{ 0.25f,0.25f }, true, false);

            engine->show_only_one_panel(pan2);
            */
            //-------------------------------------------------------------------------------


            camera_ent = engine->create_entity_with_transform();
            engine->add_component<tasy::camera>(camera_ent);

            auto light_ent = engine->create_entity();
            engine->add_component<tasy::light>(light_ent, tasy::light::types::LT_POINT, tasy::vec3_f32{0.35f, 0.35f, 0.55f}, 1000.0f);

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

            // POKEMON
            /*auto pokimon_ent = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(pokimon_ent, "assets/3D/BSurfaceMesh.001.mesh");
            auto& pokimon_scale = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, pokimon_ent);
            pokimon_scale.scale = tasy::vec3_f32{ 300, 300, 300 };
            auto& pokimon_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, pokimon_ent);
            pokimon_pos.pos = tasy::vec3_f32{ 0, 0, -500 };*/


            /*
                -----------------------AUDIO-----------------------            
            */
            prueba_Audio(engine);
            engine->play_sound(spk_ent);
        }
        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
			engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent).pos.x() += 2.0f;
            engine->look_towards_entity(camera_ent, ogre_ent, tasy::vec3_f32{ 0, 1, 0 });
            auto &rect = engine->find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, image_ent);
            rect.position.x() += 0.01f * (float)engine->get_dt();
            rect.position.y() += 0.01f * (float)engine->get_dt();

            if (engine->get_key_down(tasy::input::Space)) {
                engine->toggle_rendering_entity_visibility(ogre_ent);
            }

            //tasy::log(std::to_string(engine->get_dt()));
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