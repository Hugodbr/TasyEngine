#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
//#include <backend/tasy_rendering_types.hpp>
#include <tasy_lua_component_registry.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>
#include <functional>

namespace game_physics_updated {

    // Nuestro componente de juego personalizado
    struct tag_player { };
    struct tag_camera { };

    // Variables globales
    tasy::component tag_player_id;
    tasy::component tag_camera_id;

	tasy::entity ogre_ent;
    tasy::entity image_ent;
    
    //tasy::entity spk_ent;
    //tasy::entity bank_ent;

    tasy::entity happy_cube_Kin;
    tasy::entity happy_cube_Dyn;
    tasy::entity happy_cube_Sta;

    // If you are reading this, and you are trying to create another camera you will be as good as dead if you continue the same path you were walking
    // its a joke ;-; 
    // Just use this one
    // _/\_
    tasy::entity THE_CAMERA;

    void create_axis(tasy::engine* eng) {
        for (int i = 0; i < 4; ++i) {
			auto ent = eng->create_entity();
            eng->emplace_component<tasy::rendering_entity>(ent, "cube.mesh");
            tasy::vec3_f32 my_vec{ (i == 0) * 1.5f, (i == 1) * 1.5f, (i == 2) * 1.5f };
            eng->emplace_component<tasy::position>(ent, my_vec);
            eng->emplace_component<tasy::scale>(ent, tasy::vec3_f32{ 1.0f,1.0f,1.0f });
        }
    }

    void init_physics_test(tasy::engine* eng) {
        
        //// KINEMATIC
        happy_cube_Kin = eng->create_entity();
        eng->add_component_bundle_motion(
            happy_cube_Kin,
            tasy::vec3_f32{ 0,0,0 },
            tasy::quaternion_f32::identity,
            tasy::vec3_f32{ 1.0f,1.0f,1.0f },
            tasy::make_velocity_default(),
            tasy::make_acceleration_default()
        );
        auto [renderer, node, box] = eng->add_component_bundle_rendering_entity_aabb(
            happy_cube_Kin,
            {"cube.mesh"}
        );
        (void)renderer; (void)node; (void)box;
        auto rbk = tasy::rigidbody_kinematic();
        rbk.linear_damping_coef = 0.5;
        eng->emplace_component<tasy::rigidbody_kinematic>(happy_cube_Kin, rbk);
        eng->emplace_component<tasy::collider_box>(happy_cube_Kin, tasy::collider_box{ 0.5f,0.5f,0.5f });
        auto& pos_d = eng->find_component<tasy::position>(happy_cube_Kin);
        pos_d.pos.y() = 3.0f;

        auto& vel_k = eng->find_component<tasy::velocity>(happy_cube_Kin);
        vel_k.linear.y() = 1.0f;
        vel_k.angular_world.y() = 0.1f;
        vel_k.angular_body.x() = 1.0f;


        // DYNAMIC
        //happy_cube_Dyn = engine->create_entity_with_transform();
        //engine->add_component<tasy::rendering_entity>(happy_cube_Dyn, "cube.mesh");
        //engine->add_component<tasy::rigidbody_dynamic>(happy_cube_Dyn);
        //tasy::collider_box cb_d;
        //cb_d.half_x = 0.5f;
        //cb_d.half_y = 0.5f;
        //cb_d.half_z = 0.5f;
        //engine->add_component<tasy::collider_box>(happy_cube_Dyn, cb_d);
        //auto& pos_d = engine->find_component<tasy::position>(happy_cube_Dyn);
        //pos_d.pos.y() = 3.0f;

        // STATIC
        //happy_cube_Sta = engine->create_entity_with_transform();
        //engine->add_component<tasy::rendering_entity>(happy_cube_Sta, "cube.mesh");
        //engine->add_component<tasy::rigidbody_static>(happy_cube_Sta);
        //tasy::collider_box cb_s;
        //cb_s.half_x = 0.5f;
        //cb_s.half_y = 0.5f;
        //cb_s.half_z = 0.5f;
        //engine->add_component<tasy::collider_box>(happy_cube_Sta, cb_s);
        //auto& pos_s = engine->find_component<tasy::position>(happy_cube_Sta);
        //pos_s.pos.y() = 0.0f;



        //auto* vel = &engine->find_component_ok<tasy::velocity>(happy_cube);
    }

    void update_physics_test(tasy::engine* eng) {
        //auto& vel_k = engine->find_component<tasy::velocity>(happy_cube_Kin);
        //vel_k.linear.y() = 1.0f;
        (void)eng;
    }

    void prueba_Audio(tasy::engine* eng) {

        tasy::log("____________________Pruebas de audio_______________________");
        (void)eng;

        auto bank_ent = eng->create_entity();
        auto spk_ent = eng->create_entity();

        tasy::log("__Probando un sound__");
        //El core se añade automaticamente y se carga el sonido automaticamente justo despues
        tasy::speaker spk{
            "sound.wav",
            tasy::speaker::speaker_flags_none
        }; // Construimos primero el objeto
        tasy::speaker_core core{
            0.5f
        };
        spk.flags = tasy::speaker::speaker_flags_loop;
        eng->add_component_bundle_speaker_flat(spk_ent, spk, core);

        tasy::log("__Probando bancos__");

        tasy::event event("Tormenta");
        eng->add_component<tasy::event>
            (bank_ent, event);



        eng->play_sound(spk_ent);
        eng->play_event(bank_ent);
        float vol = -1;
        eng->get_event_parameter(bank_ent, "Volumen", vol);
        eng->set_event_parameter(bank_ent, "Volumen", 1.0f);
        eng->get_event_parameter(bank_ent, "Volumen", vol);
    }

    void prueba_input(tasy::engine* eng) {
        //return state. true if pressed
        if (eng->get_key_down(tasy::input::Key::W)) {
            tasy::log("W is pressed");
            //eng->add_force(happy_cube_Dyn, { 0.0f, 2000.0f, 0.0f }, tasy::force_mode::FORCE);

        }
		if (eng->get_key(tasy::input::Key::S)) {
            tasy::log("S is pressed");
        }
        if (eng->get_key_down(tasy::input::Key::A)) {
            tasy::log("A is pressed");
            //eng->add_torque(happy_cube_Dyn, { 0.0f, 2000.0f, 0.0f }, tasy::force_mode::FORCE);
        }
        if (eng->get_key_down(tasy::input::Key::D)) {
            tasy::log("D is pressed");
        }
        //if (eng->get_key_up(tasy::input::Key::D)) {
        //    tasy::log("D is pressed");
        //}
        if(eng->get_key(tasy::input::Esc)){}

        //return state. true if pressed
		if (eng->get_mouse(tasy::input::Mouse_L)) {
            tasy::log("Left mouse button is pressed");
        }
        if (eng->get_mouse(tasy::input::Mouse_M)) {

        }
        if (eng->get_mouse_down(tasy::input::Mouse_R)) {

        }
        if (eng->get_mouse_up(tasy::input::Mouse_X1)) {

        }

		//position and delta are in pixels, with the origin in the top left corner of the screen. 
        auto mouse_pos = eng->get_mouse_position();
        //Delta is the difference in position since the last frame
		auto mouse_delta = eng->get_mouse_delta();
        (void)mouse_delta;
        //this is a int64, ptrdiff is 64 in x64 and 32 in x32 systems
  //      ptrdiff_t mouse_x_pos = mouse_pos.x();
		//tasy::log("muerte y destrucción q si no no me deja compilar: " + std::to_string(mouse_x_pos));
        mouse_pos.x();
    }

    void init_lua(tasy::engine* eng) {
        eng->register_component_with_scripting<tag_camera>("TagCamera", "tag_camera",
            std::bind_front(&tasy::engine::emplace_component<tag_camera, tag_camera>, eng)
        );
        eng->register_component_with_scripting<tag_player>("TagPlayer", "tag_player",
            std::bind_front(&tasy::engine::emplace_component<tag_player, tag_player>, eng)
        );
    }

    void update_lua_macro_test(tasy::engine* eng) {
        // Aquí podríamos actualizar cosas cada frame si fuera necesario
        eng->find_component<tasy::position>(ogre_ent).pos.x() += static_cast<float>(1.0f * eng->get_dt());

        // ¡LA HEMOS ENCONTRADO! 'cam_ent_id' es el ID de la cámara creada por Lua.
        eng->look_towards_entity(THE_CAMERA, ogre_ent, tasy::vec3_f32{ 0, 1, 0 });
        

        auto& rect = eng->find_component<tasy::rect>(image_ent);
        rect.position.x() += 0.01f * (float)eng->get_dt();
        rect.position.y() += 0.01f * (float)eng->get_dt();

        if (eng->get_key_down(tasy::input::Space)) {
            eng->toggle_rendering_entity_visibility(ogre_ent);
        }
	}

    void init_lua_macro_test(tasy::engine* eng) {
        tasy::log("Hello from the game!");

        // LUA -----------
        init_lua(eng);

        // 2. CARGAMOS EL NIVEL DE PRUEBA
        eng->load_level("assets/nivel_1.lua");



        //UI-----------------------------------------------------------------------------
        /*
        const tasy::panel pan = engine->add_new_panel(true);
        image_ent = engine->create_entity();
        engine->add_component<tasy::image2d>(image_ent, pan, "assets/2D/stone_bricks.png", tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);
        //auto image_ent2 = engine->create_entity();
        //engine->add_component<tasy::image2d>(image_ent2, pan, "assets/2D/stone_bricks.png", tasy::vec2_f32{ 0.5,0 }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);


        auto button_ent = engine->create_entity();
        engine->add_component<tasy::button>(button_ent, pan, "assets/2D/idle.png", "assets/2D/hovering.png", "assets/2D/pressed.png", tasy::vec2_f32{ 0.0f,0.75f }, tasy::vec2_f32{ 0.25f,0.25f }, true, false);

        */
        /*
        const tasy::panel pan2 = engine->add_new_panel(true);
        auto image_ent2 = engine->create_entity();
        engine->add_component<tasy::image2d>(image_ent2, pan2, "1d_debug.png", tasy::vec2_f32{ 0.5f,0.5f }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);

        auto button_ent2 = engine->create_entity();
        engine->add_component<tasy::button>(button_ent2, pan2, "spotlight_image.png", "spheremap.png", "ogrelogo-small.jpg", tasy::vec2_f32{ 0.75f,0.75f }, tasy::vec2_f32{ 0.25f,0.25f }, true, false);

        engine->show_only_one_panel(pan2);
        */
        //-------------------------------------------------------------------------------

        //TODO: try this out
        //engine->erase_entity(image_ent);
        //engine->unregister_component(tag_camera_id);



        //Particle system creation
        /*
        ogre_ent = engine->create_entity_with_transform();
        engine->add_component<tasy::rendering_entity>(ogre_ent, "Sinbad.mesh");

        tasy::particle_generator p_gen_data{tasy::make_particle_generator_default()};
        p_gen_data.type = tasy::particle_generator::et_point;
        p_gen_data.particle_type = tasy::particle_generator::PT_STAR;

        p_gen_data.quota = 500;
        //p_gen_data.texture_name = "assets/2D/stone_bricks.png";
        p_gen_data.particle_size = tasy::vec2_f32{ 100.0f,50.0f };
        p_gen_data.emision_direction = tasy::vec3_f32{ 0.0f,1.0f,0.0f };
        p_gen_data.particles_initial_velocity = 200.0f;
        p_gen_data.angle = 30.0f;
        p_gen_data.particles_per_second = 50.0f;
        p_gen_data.time_to_live = 0.5f;
        p_gen_data.start_spectrum_initial_color = tasy::vec4_f32{ 1.0f,0.0f,0.0f,1.0f };
        p_gen_data.end_spectrum_initial_color = tasy::vec4_f32{ 0.0f,0.0f,1.0f,0.0f };
        p_gen_data.colour_change_per_second = tasy::vec4_f32{ -0.02f,0.0f,0.0f,0.0f };
        p_gen_data.particle_generates_with_random_rotation = true;
        p_gen_data.particle_min_rotation_speed = 0.0f;
        p_gen_data.particle_max_rotation_speed = 30.0f;
        */
        /*
        p_gen_data.emission_interval_max_duration = 1.0f;
        p_gen_data.emission_interval_min_duration = 1.0f;
        p_gen_data.idle_interval_max_duration = 5.0f;
        p_gen_data.idle_interval_min_duration = 5.0f;
        */
        //engine->add_component<tasy::particle_generator>(ogre_ent, p_gen_data);
        //engine->erase_component<tasy::rendering_entity>(ogre_ent); // Probamos a borrar el componente de renderizado y ver que no se muestra

        //MOVING OGRE
        //auto& ogre_scale = engine->find_component<tasy::scale>(ogre_ent);
        //ogre_scale.scale = tasy::vec3_f32{ 100, 100, 100 };
        //auto& ogre_pos = engine->find_component<tasy::position>(ogre_ent);
        //ogre_pos.pos = tasy::vec3_f32{ 0, 0, -0 };

    }

    void sky_dome_creation(tasy::engine* eng) {
        eng->set_sky_dome("assets/2D/tiling.png", 30.0f, 1.0f);
        //LOOKS AT THE DOME
        //eng->look_towards_direction(THE_CAMERA, tasy::vec3_f32{1,0.5f,1});
    }
    tasy::entity world_image_test_ent;
    //This will throw if the camera is not created previous to this call
    void prueba_world_image(tasy::engine* eng) {
		world_image_test_ent = eng->create_entity();
        eng->add_component_bundle_transform(
            world_image_test_ent,
            tasy::vec3_f32{ 0,0,0 },
            tasy::quaternion_f32::identity,
            tasy::vec3_f32{ 1.0f,1.0f,1.0f }
        );
		auto [image, node] = eng->add_component_bundle_world_image(world_image_test_ent, tasy::world_image_descriptor{ "assets/2D/stone_bricks.png" });
		eng->find_component<tasy::position>(world_image_test_ent).pos = tasy::vec3_f32{ 0,0,0 };
		eng->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });

        tasy::particle_generator_descriptor p_gen_data{ tasy::make_particle_generator_descriptor_default() };
        p_gen_data.type_emitter = tasy::particle_generator::et_point;
        p_gen_data.type_particle = tasy::particle_generator::PT_STAR;

        p_gen_data.quota = 500;
        //p_gen_data.texture_name = "assets/2D/stone_bricks.png";
        p_gen_data.particle_size = tasy::vec2_f32{ 1.0f,1.0f };
        p_gen_data.emision_direction = tasy::vec3_f32{ 0.0f,1.0f,0.0f };
        p_gen_data.particles_initial_velocity = 10.0f;
        p_gen_data.angle = 30.0f;
        p_gen_data.particles_per_second = 10.0f;
        p_gen_data.time_to_live = 0.5f;
        p_gen_data.start_spectrum_initial_color = tasy::vec4_f32{ 1.0f,0.0f,0.0f,1.0f };
        p_gen_data.end_spectrum_initial_color = tasy::vec4_f32{ 0.0f,0.0f,1.0f,0.0f };
        p_gen_data.colour_change_per_second = tasy::vec4_f32{ -0.02f,0.0f,0.0f,0.0f };
        p_gen_data.particle_generates_with_random_rotation = true;
        p_gen_data.particle_min_rotation_speed = 0.0f;
        p_gen_data.particle_max_rotation_speed = 20.0f;

        eng->add_component_particle_generator(world_image_test_ent, p_gen_data, node);
    }
    void input_based_entity_movement(tasy::engine* eng, tasy::entity ent) {
        auto& pos = eng->find_component<tasy::position>(ent);

        if (eng->get_key(tasy::input::Key::W)) {
            pos.pos += tasy::vec3_f32{ 0,0,1 } * 5.0f * (float)eng->get_dt();
        }
        if (eng->get_key(tasy::input::Key::S)) {
            pos.pos += tasy::vec3_f32{ 0,0,-1 } * 5.0f * (float)eng->get_dt();
        }
        if (eng->get_key(tasy::input::Key::A)) {
            pos.pos += tasy::vec3_f32{ 1,0,0 } * 5.0f * (float)eng->get_dt();
        }
        if (eng->get_key(tasy::input::Key::D)) {
            pos.pos += tasy::vec3_f32{ -1,0,0 } * 5.0f * (float)eng->get_dt();
        }
        if (eng->get_key(tasy::input::Key::Space)) {
            pos.pos += tasy::vec3_f32{ 0,1,0 } * 5.0f * (float)eng->get_dt();
        }
        if (eng->get_key(tasy::input::Key::LControl)) {
            pos.pos += tasy::vec3_f32{ 0,-1,0 } * 5.0f * (float)eng->get_dt();
        }
    }
    void update_prueba_world_image(tasy::engine* eng) {
        input_based_entity_movement(eng, world_image_test_ent);
        eng->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });
    }

    void prueba_first_person_camera(tasy::engine* eng)
    {
        (void)eng;
        tasy::unimplemented_fail("Use `engine::add_component_bundle_camera` instead");
        // eng->emplace_component<tasy::camera>(THE_CAMERA = eng->create_entity_with_transform());
        // float point = 12.0f;
        // eng->find_component<tasy::position>(THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
        // eng->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
        // eng->set_as_main_camera(THE_CAMERA);
    }

    //Regarding Skyvengers, we gotta update the rotation with the player's plane rotation and a
    //little lerp, to slow it up. 
    void prueba_third_person_camera(tasy::engine* eng)
    {
        (void)eng;
        tasy::unimplemented_fail("Use `engine::add_component_bundle_camera` instead");
        // eng->add_component<tasy::camera>(THE_CAMERA = eng->create_entity_with_transform());
        // eng->set_as_main_camera(THE_CAMERA);

        //In update thirt_person_camera, it is positioned accordingly to players pos
    }

    // Como ahora las creamos con lua, buscamos esas entidades para la config inicial
    // Como ahora las creamos con lua, buscamos esas entidades para la config inicial
    void bind_lua_entities(tasy::engine* eng) {

        // camara
        auto vista_camara = eng->iter<tag_camera>();
        for (auto [cam_ent_id, tag] : vista_camara) {
            THE_CAMERA = cam_ent_id;
			//auto var = engine->find_component<tasy::position>(THE_CAMERA).pos;
            eng->set_as_main_camera(THE_CAMERA);
            eng->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
        }

        // jugador exigiendo que tenga position y orientation para que Ogre no crashee
        auto vista_jugador = eng->iter<tag_player, tasy::position, tasy::orientation>();

        for (auto [jug_ent_id, tag, pos, ori] : vista_jugador) {
            world_image_test_ent = jug_ent_id;
        }

        // Solo si encontramos jugador válido
        if (world_image_test_ent != tasy::entity{}) {
            eng->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });
        }
    }

    void update_third_person_camera(tasy::engine* eng)
    {
        // Posicion
        tasy::position& player_pos_cmp = eng->find_component<tasy::position>(ogre_ent);

        tasy::vec3_f32 player_pos = player_pos_cmp.pos;

        // Forward del player 
        auto& player_ori = eng->find_component<tasy::orientation>(ogre_ent);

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
        auto& cam_pos_cmp = eng->find_component<tasy::position>(THE_CAMERA);

        cam_pos_cmp.pos = cam_pos;

        // Look at player
        eng->look_towards_point(
            THE_CAMERA,
            player_pos,
            tasy::vec3_f32{ 0, 1, 0 }
        );
    }

    bool playing_anim = false;
    tasy::entity ogre_animated_entity;
    void animation_test(tasy::engine* eng) {
        ogre_animated_entity = eng->create_entity();
        eng->add_component_bundle_transform(
            ogre_animated_entity,
            tasy::vec3_f32{ 0,0,0 },
            tasy::quaternion_f32::identity,
            tasy::vec3_f32{ 1.0f,1.0f,1.0f }
        );
        eng->emplace_component<tasy::rendering_entity>(ogre_animated_entity, "assets/3D/Raccoon.mesh");
        eng->get_all_entity_animations(ogre_animated_entity);
        eng->play_animation(ogre_animated_entity, "Idle");
        //eng->play_animation(ogre_animated_entity, "2.Walk");
        eng->get_all_entity_animations_currently_playing(ogre_animated_entity);
        playing_anim = true;
    }
    void update_anim_test(tasy::engine* eng) {
        //input_based_entity_movement(eng, ogre_animated_entity);
        if (eng->get_key_down(tasy::input::Enter)) {
            std::cout << "Toggle Anim\n";
            eng->erase_entity(ogre_animated_entity);
            playing_anim = !playing_anim;
        }
    }

    tasy::entity test_text_in_scene;
    void init_text_ui_test(tasy::engine* eng) {
        auto panel = eng->add_new_panel(true);
        const auto text = tasy::uitext_descriptor{
            .color{ 1.0f, 0.0f, 0.0f, 1.0f },
            .font_size = 24.0,
            .text = "This is a test!",
            .font_path = "assets/Roboto-Regular.ttf",
            .visible = true
        };
        test_text_in_scene = eng->create_entity();
        
        eng->add_component_bundle_text(test_text_in_scene, panel, text, {tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{0.5f,0.5f}, true});
    }

    void text_update(tasy::engine* eng) {
        if (eng->get_key_down(tasy::input::A)) {
            auto& txt = eng->find_component<tasy::uitext>(test_text_in_scene);
            txt.text = tasy::make_string(txt.text) + "a";
        }
    }

    extern "C" {
        __declspec(dllexport) bool init_game(tasy::engine* eng) {
            //init_text_ui_test(eng);
            init_lua_macro_test(eng);
  //          load_level(engine);
            //init_lua_macro_test(engine);

            //CREATE CAMARA

            //Choose your camera type:
            //prueba_first_person_camera(engine);
            //prueba_third_person_camera(engine);


            //CREATE LIGHT
            //engine->add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);

            //bind_lua_entities(engine);

            //PLEASE PUT YOUR EXAMPLES IN A FUNCTION BELOW=================================================

			create_axis(eng);
            prueba_Audio(eng);

            //auto spk = engine->iter_leading<tasy::speaker>();
            //for (auto [entity, speaker] : spk) {
            //    engine->play_sound(entity);
            //}

            THE_CAMERA = eng->create_entity();
            eng->add_component_bundle_transform(
                THE_CAMERA,
                tasy::vec3_f32{ 10,10,10 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            auto [cam, node] = eng->add_component_bundle_camera(
                THE_CAMERA,
                tasy::camera_descriptor{
                    .fov = 90.0f,
                    .near_plane_distance = 0.1f,
                    .far_plane_distance = 1000.0f,
                }
            );
            eng->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 });
            eng->set_as_main_camera(THE_CAMERA);
            eng->add_component_light(
                THE_CAMERA,
                tasy::light_descriptor{
                    .color = tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                    .range = 10000.0f,
                    .light_type = tasy::light::LT_POINT,
                },
                node
            );

            init_physics_test(eng);
            sky_dome_creation(eng);
			//prueba_world_image(engine);

            animation_test(eng);

            return true;
        }
        __declspec(dllexport) bool update_game(tasy::engine* eng) {
            (void)eng;

            //PLEASE PUT YOUR EXAMPLES IN A FUNCTION BELOW=================================================
           // prueba_input(engine);
            
            update_anim_test(eng);
            text_update(eng);
           //update_prueba_world_image(engine);
            //update_third_person_camera(engine);


            //tasy::log(std::to_string(engine->get_dt()));
            return true;
        }
        __declspec(dllexport) bool end_game(tasy::engine* eng) {
            (void)eng;
            tasy::log("Goodbye from the game!");
            return true;
        }
        __declspec(dllexport) bool fixed_update_game(tasy::engine* eng) {
            update_physics_test(eng);
            return true;
        }
	}
}