#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/tasy_rendering_types.hpp>
#include <tasy_lua_component_registry.hpp>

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


    extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* engine) {
			tasy::log("Hello from the game!");

            //LUA
            tasy::log("Registrando componentes del juego para Lua...");
            //engine->lua_component_registry.register_all()<tag_player, health>(engine);
            // engine->lua_state.script_file("assets/scripts/level_1.lua");

			auto scene_id = engine->create_and_push_scene();
            entity_id = engine->create_entity();
            engine->add_component<tasy::node>(
                engine->get_engine_cmp_id(tasy::ecs::NODE_CMP_ID),
                entity_id,
                tasy::make_identifier_from_valid<tasy::node_id_t>(scene_id)
            );
			//engine->add_component(tasy::engine::NODE_CMP_ID, entity_id, scene_id);

            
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


            tasy::log("__________________Audio tests____________________");

            engine->add_component<tasy::speaker>(engine->get_engine_cmp_id(tasy::ecs::SPEAKER_CMP_ID), entity_id);

            auto* spk = &engine->find_component<tasy::speaker>(
                engine->get_engine_cmp_id(tasy::ecs::SPEAKER_CMP_ID),
                entity_id);

            std::string name = "sound.wav";
            strcpy_s(spk->sound_name, name.c_str());
            spk->mute = false;
            spk->volumen = 0.1f;
            spk->loop = true;
            spk->threeD = false;

            //Load the audio sources on all speakers component
            engine->load_all_sounds();

            engine->play_sound(entity_id);

            //tasy::log("__________________Button tests____________________");

            ////Create entity button
            //button_id = engine->create_entity();
            //engine->add_component<tasy::node>(engine->get_engine_cmp_id(tasy::ecs::NODE_CMP_ID), button_id, scene_id);

            //// Creamos una UI //TODO - EXPONER TAMANIO VENTANA
            //TasyUI ui = TasyUI(1024, 960);
            //ui.initUI("MenuPrincipal");

            ////engine->add_component<tasy::button>(engine->get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID), button_id);

            //auto* btn = &engine->find_component<tasy::button>(
            //    engine->get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID),
            //    button_id);

            ////Change button properties
            //tasy::image2d img1 = { "1d_debug.png", {0.2, 0.2}, {0.3, 0.3} };
            //ui.addImage(img1, true);
            //// Asignamos las texturas a los diferentes estados
            //btn->image = img1;
            //btn->state = btn->Idle;
            //strcpy_s(btn->idle_texture, "1d_debug.png");
            //strcpy_s(btn->hover_texture, "1d_debug.png");
            //strcpy_s(btn->pressed_texture, "1d_debug.png");


            //tasy::log("__________________Resources tests____________________");
            //if (engine->load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::IMAGE)) tasy::log("Resource loaded");
            //else tasy::log("Resource failed to load");

            //if (engine->load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::SOUND)) tasy::log("Resource loaded");
            //else tasy::log("Resource failed to load");


            tasy::log("__________________UI tests____________________");
            tasy::TasyUI ui = engine->createUI("MenuPrincipal", 800, 600);
			//ui.addImage("1d_debug.png", 0.5f, 0.5f, 0.5f, 0.5f, true);


            //static const auto func = &tasy::LuaBinder::bind_engine_api;
			//std::cout << "Address of LuaBinder::bind_engine_api: " << static_cast<const void*>(func) << "\n";
            // engine->engine_world.allocate_resource();
            // engine->engine_world.register_resource<>();
            //auto cmp = engine->find_component<tasy::node>(engine->get_engine_cmp_id(tasy::engine::NODE_CMP_ID), entity_id);
            //
            //const std::string cmp_str = std::to_string(reinterpret_cast<size_t>(cmp.node_id));
            //tasy::log(cmp_str);
      
           // 
           // tasy::entity e = engine->create_entity();
           // const tasy::component c_int = engine->register_component();
           // const tasy::component c_float = engine->register_component();

           // engine->add_component<int>(c_int, e, 5);
           // engine->add_component<float>(c_float, e, 3.14f);

           // engine->find_component<int>(c_int, e) = 10;
           // engine->find_component<float>(c_float, e) = 6.28f;

           // const auto view = engine->engine_world.iter<const int&, const float&>(c_int, c_float);
           // // auto view = engine->engine_world.iter_leading<const int, const float>(c_int, c_float);
           // for (const auto [entity, i, f] : view) {
           //     std::cout << "entity: " << entity << "\n";
           //     std::cout << "\tint component: " << i << "\n";
           //     std::cout << "\tfloat component: " << f << "\n";
           // }
           // tasy::scene_id_t scene = engine->create_and_push_scene();

           // tasy::node_id_t camera_node;
           // tasy::camera_id_t main_camera = engine->engine_rendering.create_camera(camera_node = engine->engine_rendering.create_node(scene));
           // engine->engine_rendering.set_as_main_camera(main_camera);

           // tasy::node_id_t light_node;
           // tasy::light_id_t my_light = engine->engine_rendering.create_light(light_node = engine->engine_rendering.create_node(scene));
           // (void)my_light;

           // tasy::entity sinbad_entity = engine->create_entity();
           //// tasy::create_and_attach_entity(engine, sinbad_entity, scene, "Sinbad.mesh");

           // tasy::node sinbad_node = engine->find_component<tasy::node>(engine->node_component_id, sinbad_entity);
           // engine->engine_rendering.set_node_position(tasy::vec3_f32(0, 0, -500), sinbad_node.node_id);
           // engine->engine_rendering.scale_node(tasy::vec3_f32(100, 100, 100), sinbad_node.node_id);

           // engine->engine_rendering.set_node_position(tasy::vec3_f32(-300, 300, 300), camera_node);
           // engine->engine_rendering.node_look_at(tasy::vec3_f32(0, 0, -500), camera_node);

           // engine->erase_component<int>(c_int, e);
           // tasy::debugbreak_fail_if(!engine->erase_component_ok<float>(c_float, e));
           // 
		}
		__declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;
            //engine->find_component();
			//tasy::log("Hello from the game update!");


            // Actualizar input (mouse, teclado, etc.)
            //engine->get_mouse_position();

            ////// Actualizar rendering 
            ////rendering.update(world, input);

            ////// Renderizar un frame
            ////root.renderOneFrame();

            //// Comprobar clicks en botones con los querys
            //auto view = engine->iter<tasy::button>(engine->get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID));

            //for (auto [buttonID, button] : view)
            //{
            //    if (button.clicked)
            //    {
            //        std::cout << "Boton pulsado!\n";
            //    }
            //}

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
*/