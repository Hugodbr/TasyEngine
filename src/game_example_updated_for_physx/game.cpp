#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/components/tasy_node.hpp>
//#include <backend/tasy_rendering_types.hpp>
//#include <tasy_lua_binder.hpp>

#include <string>

namespace game {
    static tasy::entity entity_id;
	struct tag_player {
        ~tag_player() {
            tasy::log("Player destroyed!");
        }
    };

    static tasy::entity button_id;
    struct tag_button {
        ~tag_button() {
            tasy::log("Button destroyed!");
        }
    };


    extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* engine) {
			tasy::log("Hello from the game!");
			auto scene_id = engine->create_and_push_scene();
            entity_id = engine->create_entity();
            engine->add_component<tasy::node>(engine->get_engine_cmp_id(tasy::ecs::NODE_CMP_ID), entity_id, scene_id);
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

            tasy::log("__________________Button tests____________________");

            //Create entity button
            button_id = engine->create_entity();
            engine->add_component<tasy::node>(engine->get_engine_cmp_id(tasy::ecs::NODE_CMP_ID), button_id, scene_id);

            //// Creamos una UI
            //TasyUI ui = TasyUI(window->getWidth(), window->getHeight());
            //ui.initUI("MenuPrincipal");

            ////Create button and its properties
            //tasy::button button{};

            //button.image.position = { 0.4f, 0.4f };
            //button.image.scale = { 0.2f, 0.1f };

            //button.idle_texture = "button_idle";
            //button.hover_texture = "button_hover";
            //button.pressed_texture = "button_pressed";

            ////Insert in the entity
            //world.insert<tasy::button>(button_component, e, button);

            //engine->add_component<tasy::button>(engine->get_engine_cmp_id(tasy::ecs::BUTTON_CMP_ID), button_id);

            tasy::log("__________________Resources tests____________________");
            if (engine->load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::IMAGE)) tasy::log("Resource loaded");
            else tasy::log("Resource failed to load");

            if (engine->load("1d_debug.png", tasy::TASY_RESOURCE_TYPE::SOUND)) tasy::log("Resource loaded");
            else tasy::log("Resource failed to load");
            

            //static const auto func = &tasy::LuaBinder::bind_engine_api;
			//std::cout << "Address of LuaBinder::bind_engine_api: " << static_cast<const void*>(func) << "\n";
            // engine->engine_world.allocate_resource();
            // engine->engine_world.register_resource<>();
            //auto cmp = engine->find_component<tasy::node>(engine->get_engine_cmp_id(tasy::engine::NODE_CMP_ID), entity_id);
            //
            //const std::string cmp_str = std::to_string(reinterpret_cast<size_t>(cmp.node_id));
            //tasy::log(cmp_str);
      
            /*
            tasy::entity e = engine->create_entity();
            const tasy::component c_int = engine->register_component();
            const tasy::component c_float = engine->register_component();

            engine->add_component<int>(c_int, e, 5);
            engine->add_component<float>(c_float, e, 3.14f);

            engine->find_component<int>(c_int, e) = 10;
            engine->find_component<float>(c_float, e) = 6.28f;

            const auto view = engine->engine_world.iter<const int&, const float&>(c_int, c_float);
            // auto view = engine->engine_world.iter_leading<const int, const float>(c_int, c_float);
            for (const auto [entity, i, f] : view) {
                std::cout << "entity: " << entity << "\n";
                std::cout << "\tint component: " << i << "\n";
                std::cout << "\tfloat component: " << f << "\n";
            }
            tasy::scene_id_t scene = engine->create_and_push_scene();

            tasy::node_id_t camera_node;
            tasy::camera_id_t main_camera = engine->engine_rendering.create_camera(camera_node = engine->engine_rendering.create_node(scene));
            engine->engine_rendering.set_as_main_camera(main_camera);

            tasy::node_id_t light_node;
            tasy::light_id_t my_light = engine->engine_rendering.create_light(light_node = engine->engine_rendering.create_node(scene));
            (void)my_light;

            tasy::entity sinbad_entity = engine->create_entity();
           // tasy::create_and_attach_entity(engine, sinbad_entity, scene, "Sinbad.mesh");

            tasy::node sinbad_node = engine->find_component<tasy::node>(engine->node_component_id, sinbad_entity);
            engine->engine_rendering.set_node_position(tasy::vec3_f32(0, 0, -500), sinbad_node.node_id);
            engine->engine_rendering.scale_node(tasy::vec3_f32(100, 100, 100), sinbad_node.node_id);

            engine->engine_rendering.set_node_position(tasy::vec3_f32(-300, 300, 300), camera_node);
            engine->engine_rendering.node_look_at(tasy::vec3_f32(0, 0, -500), camera_node);

            engine->erase_component<int>(c_int, e);
            tasy::debugbreak_fail_if(!engine->erase_component_ok<float>(c_float, e));
            */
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