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

/*

namespace game {
    static tasy::entity entity_id;
	struct tag_player {
        ~tag_player() {
            tasy::log("Player destroyed!");
        }
    };

    tasy_maybe_unused static tasy::entity button_id;
    struct tag_button {
        ~tag_button() {
            tasy::log("Button destroyed!");
        }
    };

    tasy_maybe_unused static void init_lua_game(tasy::engine &engine) {
        //LUA
        tasy::log("Registrando componentes del juego para Lua...");
        //engine.lua_component_registry.register_all()<tag_player, health>(engine);
        // engine.lua_state.script_file("assets/scripts/level_1.lua");
		auto scene_id = engine.create_and_push_scene();
        entity_id = engine.create_entity();
        engine.add_component<tasy::node>(
            engine.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID),
            entity_id,
            tasy::make_identifier_from_valid<tasy::node_id_t>(scene_id)
        );
		//engine.add_component(tasy::engine::NODE_CMP_ID, entity_id, scene_id);
    }
    tasy_maybe_unused static void init_empty_component_game(tasy::engine &engine) {        
        (void)engine; 
        tasy::any_vector v{};
        v.push<tag_player>({});
        v.push<tag_player>({});
        v.push<tag_player>({});
        
        tasy::log("Iterating over players...");
        for (const auto& player : v.iter<tag_player>()) {
            (void)player;
            tasy::log("Found a player!");
        }
        v.destroy<tag_player>();
    }
    tasy_maybe_unused static void init_audio_game(tasy::engine &engine) {
        tasy::log("__________________Audio tests____________________");

        engine.add_component<tasy::speaker>(engine.get_engine_cmp_id(tasy::ecs::SPEAKER_CMP_ID), entity_id);

        auto* spk = &engine.find_component<tasy::speaker>(
            engine.get_engine_cmp_id(tasy::ecs::SPEAKER_CMP_ID),
            entity_id);

        std::string name = "sound.wav";
        strcpy_s(spk->sound_name, name.c_str());
        spk->mute = false;
        spk->volumen = 0.1f;
        spk->loop = true;
        spk->threeD = false;

        //Load the audio sources on all speakers component
        engine.load_all_sounds();

        engine.play_sound(entity_id);
    }
    tasy_maybe_unused static void init_buttons_game(tasy::engine &engine) {
        tasy::log("__________________ Button Tests __________________");
        const auto scene_id = engine.create_and_push_scene();
        // Crear entidad boton
        button_id = engine.create_entity();

        // Añadir node
        engine.add_component<tasy::node>(
            engine.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID),
            button_id,
            tasy::make_identifier_from_valid<tasy::node_id_t>(scene_id)
        );

        // Añadir componentes
        engine.add_component<tasy::button>(
            engine.get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID),
            button_id
        );

        engine.add_component<tasy::rect>(
            engine.get_engine_cmp_id(tasy::ecs::RECT_CMP_ID),
            button_id
        );

        engine.add_component<tasy::image2d>(
            engine.get_engine_cmp_id(tasy::ecs::IMAGE2D_CMP_ID),
            button_id
        );

        // Obtener referencias
        auto* btn = &engine.find_component<tasy::button>(
            engine.get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID),
            button_id);

        auto* rect = &engine.find_component<tasy::rect>(
            engine.get_engine_cmp_id(tasy::ecs::RECT_CMP_ID),
            button_id);

        auto* img = &engine.find_component<tasy::image2d>(
            engine.get_engine_cmp_id(tasy::ecs::IMAGE2D_CMP_ID),
            button_id);

        // CONFIGURAR RECT 
        rect->position = { 0.3f, 0.3f };
        rect->scale = { 0.3f, 0.2f };
        rect->center = false;

        // CONFIGURAR IMAGEN
        strcpy_s(img->name, "1d_debug.png");

        // CONFIGURAR BUTTON
        strcpy_s(btn->idle_texture, "1d_debug.png");
        strcpy_s(btn->hover_texture, "1d_debug.png");
        strcpy_s(btn->pressed_texture, "1d_debug.png");
        btn->state = tasy::button::Idle;
    }
    tasy_maybe_unused static void init_resources_game(tasy::engine &engine) {
        (void)engine;
        //tasy::log("__________________Resources tests____________________");
        //if (engine.load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::IMAGE)) tasy::log("Resource loaded");
        //else tasy::log("Resource failed to load");

        //if (engine.load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::SOUND)) tasy::log("Resource loaded");
        //else tasy::log("Resource failed to load");
    }
    tasy_maybe_unused static void init_ui_game(tasy::engine &engine) {
        (void)engine;
        // tasy::log("__________________UI tests____________________");
        // tasy::TasyUI ui = engine.createUI("MenuPrincipal", 800, 600);
		// //ui.addImage("1d_debug.png", 0.5f, 0.5f, 0.5f, 0.5f, true);
    }
    tasy_maybe_unused static void init_rendering_physics_game(tasy::engine &engine) {
        const auto scene = engine.create_and_push_scene();
        const auto camera_entity = engine.create_entity_with_transform();
        const auto light_entity = engine.create_entity_with_transform();
        const auto ogre_entity = engine.create_entity_with_transform();

        engine.add_component<tasy::camera>(camera_entity, scene);
        engine.add_component<tasy::light>(light_entity, scene);
        engine.add_component<tasy::rendering_entity>(ogre_entity, "Sinbad.mesh");

        // static const auto camera_cmp_id = engine.get_engine_cmp_id(tasy::ecs::CAMERA_CMP_ID);
        // static const auto light_cmp_id = engine.get_engine_cmp_id(tasy::ecs::LIGHT_CMP_ID);
        // static const auto node_cmp_id = engine.get_engine_cmp_id(tasy::ecs::NODE_CMP_ID);
        // static const auto rendering_entity_cmp_id = engine.get_engine_cmp_id(tasy::ecs::ENTITY_CMP_ID);
        static const auto position_cmp_id = engine.get_engine_cmp_id(tasy::ecs::POSITION_CMP_ID);
        static const auto orientation_cmp_id = engine.get_engine_cmp_id(tasy::ecs::ORIENTATION_CMP_ID);
        static const auto scale_cmp_id = engine.get_engine_cmp_id(tasy::ecs::SCALE_CMP_ID);

        auto &ogre_scale = engine.find_component<tasy::scale>(scale_cmp_id, ogre_entity);
        ogre_scale.scale = { 100.0f, 100.0f, 100.0f };
        auto &ogre_position = engine.find_component<tasy::position>(position_cmp_id, ogre_entity);
        ogre_position.pos = { 0.0f, 0.0f, -500.0f };

        auto &camera_position = engine.find_component<tasy::position>(position_cmp_id, camera_entity);
        camera_position.pos = { -300.0f, 300.0f, 300.0f };
        auto &camera_orientation = engine.find_component<tasy::orientation>(orientation_cmp_id, camera_entity);
        camera_orientation.orientation = tasy::quaternion_look_z_up<float>(
            ogre_position.pos - camera_position.pos,
            tasy::vec3_f32{ 0.0f, 1.0f, 0.0f }
        );
    }
    extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* engine) {
			tasy::log("Hello from the game!");
            // init_lua_game(*engine);
            // init_empty_component_game(*engine);
            // init_audio_game(*engine);
            // init_buttons_game(*engine);
            // init_resources_game(*engine);
            // init_ui_game(*engine);
            init_rendering_physics_game(*engine);
		}
		__declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
            //engine.find_component();
			//tasy::log("Hello from the game update!");


            // ------- BUTTON TEST UPDATE --------

            // Iterar botones
            auto view = engine->iter<tasy::button, tasy::rect, tasy::image2d>(
                engine->get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID),
                engine->get_engine_cmp_id(tasy::ecs::RECT_CMP_ID),
                engine->get_engine_cmp_id(tasy::ecs::IMAGE2D_CMP_ID)
            );

            for (auto [entity, btn, rect, img] : view)
            {
                // Actualizar botón
                engine->update_button(button_id, 800, 600);

                // CAMBIAR TEXTURA SEGUN ESTADO
                switch (btn.state)
                {
                case tasy::button::Idle:
                    strcpy_s(img.name, btn.idle_texture);
                    break;

                case tasy::button::Hovered:
                    strcpy_s(img.name, btn.idle_texture);
                    break;

                case tasy::button::Pressed:
                    strcpy_s(img.name, btn.idle_texture);
                    break;
                }

                // DEBUG CLICK
                if (btn.clicked)
                {
                    std::cout << "BOTON PULSADO!\n";
                }
            }
		}
		__declspec(dllexport) void end_game(tasy::engine* engine) {
			tasy::log("Goodbye from the game!");
			engine->erase_entity(entity_id);
            //engine->erase_component<tasy::node>(engine->node_component_id, sinbad_entity);

            engine->erase_entity(button_id);
		}
		__declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
            (void)engine;
		}
	}
}
*/