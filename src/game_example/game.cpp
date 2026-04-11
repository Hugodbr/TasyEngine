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
        int player_id;
    };
    struct tag_camera {};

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

    void create_axis(tasy::engine* engine) {
        for (int i = 0; i < 4; ++i) {
			auto ent = engine->create_entity();
			engine->add_component<tasy::rendering_entity>(ent, "cube.mesh");
            tasy::vec3_f32 my_vec{ (i == 0) * 1.5f, (i == 1) * 1.5f, (i == 2) * 1.5f };
			engine->add_component<tasy::position>(ent, my_vec);
			engine->add_component<tasy::scale>(ent, tasy::vec3_f32{ 1.0f,1.0f,1.0f });
        }
    }

    void init_physics_test(tasy::engine* engine) {
        
        //// KINEMATIC
        happy_cube_Kin = engine->create_entity_with_transform();
        engine->add_component<tasy::rendering_entity>(happy_cube_Kin, "cube.mesh");
        auto rbk = tasy::rigidbody_kinematic();
        rbk.linear_damping_coef = 0.5;
        engine->add_component<tasy::rigidbody_kinematic>(happy_cube_Kin, rbk);
        engine->add_component<tasy::collider_box>(happy_cube_Kin);
        auto& pos_d = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Kin);
        pos_d.pos.y() = 3.0f;

        auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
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
        //auto& pos_d = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Dyn);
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
        //auto& pos_s = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Sta);
        //pos_s.pos.y() = 0.0f;



        //auto* vel = &engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube);
    }

    void update_physics_test(tasy::engine* engine) {
        //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
        //vel_k.linear.y() = 1.0f;
        (void)engine;
    }

    void prueba_Audio(tasy::engine* engine) {

        tasy::log("____________________Pruebas de audio_______________________");
        (void)engine;

        auto bank_ent = engine->create_entity();
        auto spk_ent = engine->create_entity();

        tasy::log("__Probando un sound__");
        //El core se añade automaticamente y se carga el sonido automaticamente justo despues
        tasy::speaker spk("sound.wav"); // Construimos primero el objeto
        spk.flags = tasy::speaker::speaker_flags_loop;
        engine->add_component<tasy::speaker>
            (spk_ent, spk);

        //Si queremos cambiar el volumen por ejemplo:
        auto* core = &engine->find_component<tasy::speaker_core>(tasy::ecs::SPEAKER_CORE_CMP_ID, spk_ent);

        core->volume = 0.5;

        tasy::log("__Probando bancos__");

        tasy::event event("Tormenta");
        engine->add_component<tasy::event>
            (bank_ent, event);



        engine->play_sound(spk_ent);
        engine->play_event(bank_ent);
        float vol = -1;
        engine->get_event_parameter(bank_ent, "Volumen", vol);
        engine->set_event_parameter(bank_ent, "Volumen", 1.0f);
        engine->get_event_parameter(bank_ent, "Volumen", vol);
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

    void init_lua(tasy::engine* engine) {

        (void)engine;
        /*
        // registramos el tag camera
        engine->lua_state.new_usertype<tag_camera>("TagCamera",
            sol::constructors<tag_camera()>()
        );

        tag_camera_id = engine->register_component(); // Lo guardamos en la global

        engine->lua_component_registry->register_component_type<tag_camera>("tag_camera",
            [engine](tasy::entity ent, tag_camera data) {
                engine->add_component<tag_camera>(tag_camera_id, ent, data);
            }
        );

        //____COMPONENTE PROPIO____
        // registramos el tag player (le enseñamos a la maquina de lua como es tag_player)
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

         */
    }


    // funcion para leer el bloque "Configuracion" de Lua
    void load_lua_configuration(tasy::engine* engine, sol::table config_data) {

        // Cargamos el SkyDome (Si existe en el archivo Lua)
        if (config_data["sky_dome"].valid()) {
            sol::table sky_dome = config_data["sky_dome"];

            // Usamos .get_or() por si a tu amiga se le olvida poner un parámetro, que tenga valores por defecto y no crashee
            std::string textura = sky_dome.get_or("textura", std::string("assets/2D/tiling.png"));
            float curvatura = sky_dome.get_or("curvatura", 30.0f);
            float repeticion = sky_dome.get_or("repeticion", 1.0f);

            engine->set_sky_dome(textura, curvatura, repeticion);
            tasy::log("Configuracion global (SkyDome) cargada con exito.");
        }

        // estaria bien para un futuro añadir aqui gravedad
        // añadir en Lua 'gravedad = -9.8'
        // if (config_data["gravedad"].valid()) { ... }
    }

    void load_level(tasy::engine* engine) {

        (void)engine;
        /*
        try {

            tasy::log("Cargando nivel_1.lua...");
            // Ejecutamos el script y recogemos la tabla
            sol::table nivel_data = engine->lua_state.script_file("assets/nivel_1.lua");

            // Recorremos la tabla creando las entidades
            for (auto& pair : nivel_data) {
                std::string nombre_clave = pair.first.as<std::string>();
                sol::table data = pair.second.as<sol::table>();
                // Si es configuración, delegamos a nuestra función experta
                if (nombre_clave == "Configuracion") {
                    load_lua_configuration(engine, data);
                }
                // Si es una entidad normal
                else {
                    sol::table components_lua = data["components"];

                    if (components_lua.valid()) {
                        tasy::entity nueva_entidad = engine->create_entity();

                        // Inyectamos los componentes usando la fabrica
                        engine->lua_component_registry->parse_lua_components(components_lua, nueva_entidad);
                        
                        tasy::log("Entidad cargada desde Lua: " + nombre_clave);
                    }
                    else {
                        tasy::log("ADVERTENCIA: La entidad " + nombre_clave + " no tiene tabla 'components'.");
                    }
                }
            }

        }
        catch (const sol::error& e) {
            tasy::log("ERROR LUA: " + std::string(e.what()));
        }
        */
    }

    void update_lua_macro_test(tasy::engine* engine) {
        // Aquí podríamos actualizar cosas cada frame si fuera necesario
        engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent).pos.x() += static_cast<float>(1.0f * engine->get_dt());

        // ¡LA HEMOS ENCONTRADO! 'cam_ent_id' es el ID de la cámara creada por Lua.
        engine->look_towards_entity(THE_CAMERA, ogre_ent, tasy::vec3_f32{ 0, 1, 0 });
        

        auto& rect = engine->find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, image_ent);
        rect.position.x() += 0.01f * (float)engine->get_dt();
        rect.position.y() += 0.01f * (float)engine->get_dt();

        if (engine->get_key_down(tasy::input::Space)) {
            engine->toggle_rendering_entity_visibility(ogre_ent);
        }
	}

    void init_lua_macro_test(tasy::engine* engine) {
        tasy::log("Hello from the game!");

        // LUA -----------
        init_lua(engine);

        // 2. CARGAMOS EL NIVEL DE PRUEBA
        load_level(engine);

        // RENDERING
        //auto scene = engine->create_and_push_scene();


        //UI-----------------------------------------------------------------------------
        const tasy::panel pan = engine->add_new_panel(true);
        image_ent = engine->create_entity();
        engine->add_component<tasy::image2d>(image_ent, pan, "assets/2D/stone_bricks.png", tasy::vec2_f32{ 0,0 }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);
        //auto image_ent2 = engine->create_entity();
        //engine->add_component<tasy::image2d>(image_ent2, pan, "assets/2D/stone_bricks.png", tasy::vec2_f32{ 0.5,0 }, tasy::vec2_f32{ 0.10f,0.10f }, true, true);


        auto button_ent = engine->create_entity();
        engine->add_component<tasy::button>(button_ent, pan, "assets/2D/idle.png", "assets/2D/hovering.png", "assets/2D/pressed.png", tasy::vec2_f32{ 0.0f,0.75f }, tasy::vec2_f32{ 0.25f,0.25f }, true, false);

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
        /*
        p_gen_data.emission_interval_max_duration = 1.0f;
        p_gen_data.emission_interval_min_duration = 1.0f;
        p_gen_data.idle_interval_max_duration = 5.0f;
        p_gen_data.idle_interval_min_duration = 5.0f;
        */
        //engine->add_component<tasy::particle_generator>(ogre_ent, p_gen_data);
        //engine->erase_component<tasy::rendering_entity>(ogre_ent); // Probamos a borrar el componente de renderizado y ver que no se muestra

        //MOVING OGRE
        //auto& ogre_scale = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, ogre_ent);
        //ogre_scale.scale = tasy::vec3_f32{ 100, 100, 100 };
        auto& ogre_pos = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        ogre_pos.pos = tasy::vec3_f32{ 0, 0, -0 };

    }

    void sky_dome_creation(tasy::engine* eng) {
        eng->set_sky_dome("assets/2D/tiling.png", 30.0f, 1.0f);
        //LOOKS AT THE DOME
        //eng->look_towards_direction(THE_CAMERA, tasy::vec3_f32{1,0.5f,1});
    }
    tasy::entity world_image_test_ent;
    //This will throw if the camera is not created previous to this call
    void prueba_world_image(tasy::engine* eng) {
		world_image_test_ent = eng->create_entity_with_transform();
		eng->add_component<tasy::world_image>(world_image_test_ent, "assets/2D/stone_bricks.png");
		eng->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, world_image_test_ent).pos = tasy::vec3_f32{ 0,0,0 };
		eng->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });
    }
    void update_prueba_world_image(tasy::engine* eng) {
        auto& pos = eng->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, world_image_test_ent);
	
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
        eng->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });
    }

    void prueba_first_person_camera(tasy::engine* engine)
    {
        engine->add_component<tasy::camera>(THE_CAMERA = engine->create_entity_with_transform());
        float point = 12.0f;
        engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos = tasy::vec3_f32{ point, point, point };
        engine->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
        engine->set_as_main_camera(THE_CAMERA);
    }

    //Regarding Skyvengers, we gotta update the rotation with the player's plane rotation and a
    //little lerp, to slow it up. 
    void prueba_third_person_camera(tasy::engine* engine)
    {
        engine->add_component<tasy::camera>(THE_CAMERA = engine->create_entity_with_transform());
        engine->set_as_main_camera(THE_CAMERA);

        //In update thirt_person_camera, it is positioned accordingly to players pos
    }

    // Como ahora las creamos con lua, buscamos esas entidades para la config inicial
    // Como ahora las creamos con lua, buscamos esas entidades para la config inicial
    void bind_lua_entities(tasy::engine* engine) {

        // camara
        auto vista_camara = engine->iter<tag_camera>(tag_camera_id);
        for (auto [cam_ent_id, tag] : vista_camara) {
            THE_CAMERA = cam_ent_id;
			//auto var = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos;
            engine->set_as_main_camera(THE_CAMERA);
            engine->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
        }

        // jugador exigiendo que tenga position y orientation para que Ogre no crashee
        auto vista_jugador = engine->iter<tag_player, tasy::position, tasy::orientation>(
            tag_player_id, tasy::ecs::POSITION_CMP_ID, tasy::ecs::ORIENTATION_CMP_ID
        );

        for (auto [jug_ent_id, tag, pos, ori] : vista_jugador) {
            world_image_test_ent = jug_ent_id;
        }

        // Solo si encontramos jugador válido
        if (world_image_test_ent != tasy::entity{}) {
            engine->look_towards_entity(world_image_test_ent, THE_CAMERA, tasy::vec3_f32{ 0,1,0 });
        }
    }

    void update_third_person_camera(tasy::engine* engine)
    {
        // Posicion
        tasy::position& player_pos_cmp = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);

        tasy::vec3_f32 player_pos = player_pos_cmp.pos;

        // Forward del player 
        auto& player_ori = engine->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, ogre_ent);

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

    extern "C" {
        __declspec(dllexport) void init_game(tasy::engine* engine) {

//            init_lua(engine);
  //          load_level(engine);

            //CREATE CAMARA

            //Choose your camera type:
            //prueba_first_person_camera(engine);
            //prueba_third_person_camera(engine);


            //CREATE LIGHT
            //engine->add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);

    //        bind_lua_entities(engine);

            //PLEASE PUT YOUR EXAMPLES IN A FUNCTION BELOW=================================================

			//create_axis(engine);
            prueba_Audio(engine);

            auto spk = engine->iter_leading<tasy::speaker>(tasy::ecs::SPEAKER_CMP_ID);
            for (auto [entity, speaker] : spk) {
                engine->play_sound(entity);
            }
            

            init_physics_test(engine);
            //sky_dome_creation(engine);
			//prueba_world_image(engine);
        }
        __declspec(dllexport) void update_game(tasy::engine* engine) {
            (void)engine;

            //PLEASE PUT YOUR EXAMPLES IN A FUNCTION BELOW=================================================
           // prueba_input(engine);
            
           // update_prueba_world_image(engine);
            //update_third_person_camera(engine);


            //tasy::log(std::to_string(engine->get_dt()));
        }
        __declspec(dllexport) void end_game(tasy::engine* engine) {
            (void)engine;
            tasy::log("Goodbye from the game!");
        }
        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
            update_physics_test(engine);
        }
	}
}