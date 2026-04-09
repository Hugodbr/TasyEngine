#include <iostream>
#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <string>


namespace game_physics_updated {

    // Nuestro componente de juego personalizado
    struct tag_player {
        int player_id = 1;
    };
    struct tag_camera {};

    // Variables globales
    tasy::component tag_player_id;
    tasy::component tag_camera_id;

    tasy::entity ogre_ent;
    tasy::entity image_ent;

    tasy::entity spk_ent;
    tasy::entity bank_ent;

    tasy::entity happy_cube_Kin;
    tasy::entity happy_cube_Dyn;
    tasy::entity happy_cube_Sta;

    // If you are reading this, and you are trying to create another camera you will be as good as dead if you continue the same path you were walking
    // its a joke ;-; 
    // Just use this one
    // _/\_
    tasy::entity THE_CAMERA;

    //=========================================================================================
    // RAYCAST TEST
    //=========================================================================================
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

    void update_input(tasy::engine* eng) {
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
            eng->add_torque(happy_cube_Dyn, { 0.0f, 2000.0f, 0.0f }, tasy::force_mode::FORCE);
        }
        if (eng->get_key_down(tasy::input::Key::D)) {
            tasy::log("D is pressed");
        }
        //if (eng->get_key_up(tasy::input::Key::D)) {
        //    tasy::log("D is pressed");
        //}
        if (eng->get_key(tasy::input::Esc)) {}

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
        //this is a int64, ptrdiff is 64 in x64 and 32 in x32 systems
  //      ptrdiff_t mouse_x_pos = mouse_pos.x();
        //tasy::log("muerte y destrucción q si no no me deja compilar: " + std::to_string(mouse_x_pos));
        mouse_pos.x();
    }
#pragma endregion utilities



#pragma region raycast_test
    void init_raycast_test(tasy::engine* engine)
    {
        engine->create_physical_world();

        //This is a box that falls
        ogre_ent = engine->create_entity_with_transform();
        tasy::rigidbody_dynamic rbd;
        engine->add_component<tasy::rigidbody_dynamic>(ogre_ent, rbd);
        tasy::collider_box cb;
        cb.half_extends = { 0.5f, 0.5f, 0.5f };
        engine->add_component<tasy::collider_box>(ogre_ent, cb);

        auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        pos.value().get().pos.y() = 20.0f;
        pos.value().get().pos.x() = 1.0f;

        //This is a static sphere
        tasy::entity ent2 = engine->create_entity_with_transform();
        tasy::rigidbody_static rbs;
        engine->add_component<tasy::rigidbody_static>(ent2, rbs);

        tasy::collider_sphere cb3;
        cb3.radius = 5.0f;
        engine->add_component<tasy::collider_sphere>(ent2, cb3);
    }

    void fixed_update_raycast_test(tasy::engine* engine)
    {
        auto pos = engine->find_component_ok<tasy::position>(tasy::ecs::POSITION_CMP_ID, ogre_ent);
        std::cout << "y= " << pos.value().get().pos.y() << std::endl;

        auto vel = engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, ogre_ent);
        std::cout << "Vy= " << vel.value().get().linear.y() << std::endl;

        auto& p = pos.value().get().pos;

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

#pragma endregion raycast_test



#pragma region kinematic_test
    void init_kinematic_test(tasy::engine* engine) {

        //// KINEMATIC
        happy_cube_Kin = engine->create_entity_with_transform();
        engine->add_component<tasy::rendering_entity>(happy_cube_Kin, "Sinbad.mesh");
        auto aabb_kin = engine->get_AABB_size(happy_cube_Kin);
        std::cout << "aabb happy cube kin: " << aabb_kin << std::endl;
        auto& s_k = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, happy_cube_Kin);
        std::cout << "original scale happy cube kin: " << s_k.scale << std::endl;
        // If I want it to have height 1
        // If scale.x = scale.y = scale.z the model has original proportions
        // The following operation on scale (scale/scalar) implies conserved porportions:
        std::cout << "aabb_kin.x(): " << aabb_kin.x() << std::endl;
        float final_height = 1.0f; // the height I want the model to have 
        s_k.scale = s_k.scale/aabb_kin.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
        std::cout << "scale / float happy cube kin: " << s_k.scale << std::endl;
        std::cout << "happy kin current size: " << s_k.scale * aabb_kin << std::endl;


        auto rbk = tasy::rigidbody_kinematic();
        //auto rbk = tasy::rigidbody_dynamic();
        rbk.linear_damping_coef = 0.5f;
        rbk.angular_damping_coef = 0.5f;
        engine->add_component<tasy::rigidbody_kinematic>(happy_cube_Kin, rbk);
        //engine->add_component<tasy::rigidbody_dynamic>(happy_cube_Kin, rbk);
        //tasy::collider_box cb_k;
        //engine->add_component<tasy::collider_box>(happy_cube_Kin, cb_k);
        engine->add_component<tasy::collider_box>(happy_cube_Kin);
        auto& col_k = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, happy_cube_Kin);
        std::cout << "happy cube kin collider: "  << col_k.half_extends << std::endl;
        std::cout << "happy cube kin collider2x: "  << col_k.half_extends * 2 << std::endl;
        auto& pos_d = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Kin);
        pos_d.pos.y() = 2.0f;

        //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
        //vel_k.linear.y() = -0.5f;

        //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
        //vel_k.linear.y() = 1.0f;
        //vel_k.angular_world.y() = 0.1f;
        //vel_k.angular_body.x() = 1.0f;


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
        happy_cube_Sta = engine->create_entity_with_transform();
        engine->add_component<tasy::rendering_entity>(happy_cube_Sta, "cube.mesh");
        auto& s_s = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, happy_cube_Sta);
        auto aabb_s = engine->get_AABB_size(happy_cube_Sta);
        std::cout << "aabb cube original: " << aabb_s << std::endl;
        s_s.scale /= aabb_s.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
        std::cout << "cube: scale / float: " << s_s.scale << std::endl;
        std::cout << "cube current size: " << s_s.scale * aabb_s << std::endl;
        s_s.scale = { 10.0f, s_s.scale.y(), 10.0f };
        engine->add_component<tasy::rigidbody_static>(happy_cube_Sta);
        //engine->add_component<tasy::rigidbody_dynamic>(happy_cube_Sta);
        //tasy::collider_box cb_s;
        //cb_s.half_extends = tasy::vec3_f32::one * 0.5f;
        engine->add_component<tasy::collider_box>(happy_cube_Sta);
        auto& pos_s = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Sta);
        pos_s.pos.y() = -1.0f;



        //auto* vel = &engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube);
    }

    void fixed_update_kinematic_test(tasy::engine* engine) {
        auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
        vel_k.linear.y() = -0.5f;
        (void)engine;
    }


    void update_kinematic_input(tasy::engine* eng) {
        //return state. true if pressed
        if (eng->get_key(tasy::input::Key::W)) {
            //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            //acc.linear.x() = 10.0f;
            //acc.angular_body.x() = 10.0f;

            //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube_Kin);
            //vel_k.linear.y() = 1.0f;
            //vel_k.angular_world.y() = 0.1f;
            //vel_k.angular_body.x() = 1.0f;

            //eng->add_torque(happy_cube_Kin, { 0.0f, 0.0f, -1.0f }, tasy::force_mode::FORCE);

            auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            acc.linear.z() = 10.0f;
            // get forward for the current orientation
            // acc.lienar = forward * acc_mag
        }
        if (eng->get_key(tasy::input::Key::S)) {
            //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            //acc.angular_body.x() = -10.0f;
            //eng->add_torque(happy_cube_Kin, { 0.0f, 0.0f, 1.0f }, tasy::force_mode::FORCE);
        }
        if (eng->get_key(tasy::input::Key::A)) {
            //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            //acc.angular_body.y() = -10.0f;
            //eng->add_torque(happy_cube_Kin, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::FORCE);
        }
        if (eng->get_key(tasy::input::Key::D)) {
            //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            //acc.angular_body.y() = 10.0f;
            //eng->add_torque(happy_cube_Kin, { 0.0f, -1.0f, 0.0f }, tasy::force_mode::FORCE);
        }
        if (eng->get_key(tasy::input::Key::Space)) {
            //auto& acc = eng->find_component<tasy::velocity>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            //acc.linear.y() = 50.0f;
            //eng->add_force(happy_cube_Kin, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::VELOCITY);
        }


        if (eng->get_key(tasy::input::Up)) {
            auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            acc.linear.x() = 10.0f;
        }
        if (eng->get_key(tasy::input::Down)) {
            auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, happy_cube_Kin);
            acc.linear.z() = 10.0f;
        }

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
        //this is a int64, ptrdiff is 64 in x64 and 32 in x32 systems
  //      ptrdiff_t mouse_x_pos = mouse_pos.x();
        //tasy::log("muerte y destrucción q si no no me deja compilar: " + std::to_string(mouse_x_pos));
        mouse_pos.x();
    }
#pragma endregion kinematic_test

    extern "C" {

        __declspec(dllexport) void init_game(tasy::engine* engine) 
        {
            tasy::log("Hello from the PHYSX game!");

            init_kinematic_test(engine);

            //====================
            // Camera that follows
            // ===================
            //auto camera_follower = happy_cube_Kin;
            //engine->add_component<tasy::camera>(camera_follower);
            //auto& pos_d = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, camera_follower);
            //pos_d.pos = { 0.0f, 0.0f, 5.0f };

            //auto& cam_d = engine->find_component<tasy::camera>(tasy::ecs::CAMERA_CMP_ID, camera_follower);
            //cam_d.fov = 45.0f;

            //engine->look_towards_point(camera_follower, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
            //engine->set_as_main_camera(camera_follower);


            //====================
            // Static camera
            // ===================
            //CREATE CAMARA
            engine->add_component<tasy::camera>(THE_CAMERA = engine->create_entity_with_transform());

            auto& cam_d = engine->find_component<tasy::camera>(tasy::ecs::CAMERA_CMP_ID, THE_CAMERA);
            cam_d.fov = 45.0f;

            float point = 5.0f;
            engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, THE_CAMERA).pos = tasy::vec3_f32{ point, 0.0f, point };
            engine->look_towards_point(THE_CAMERA, tasy::vec3_f32{ 0, 0, 0 }, tasy::vec3_f32{ 0, 1, 0 });
            engine->set_as_main_camera(THE_CAMERA);

            //==============================================================================================
            //CREATE LIGHT
            engine->add_component<tasy::light>(THE_CAMERA, tasy::light::LT_POINT, tasy::vec3_f32{ 1.0f,1.0f,1.0f }, 10000.0f);

            //PLEASE PUT YOUR EXAMPLES IN A FUNCTION BELOW=================================================

            //init_raycast_test(engine);

        }

        __declspec(dllexport) void update_game(tasy::engine* engine) 
        {
            //update_input(engine);
            update_kinematic_input(engine);
            (void)engine;
        }


        __declspec(dllexport) void end_game(tasy::engine* engine) 
        {
            (void)engine;
            tasy::log("Goodbye from the PHYSX game!");
        }

        __declspec(dllexport) void fixed_update_game(tasy::engine* engine) 
        {
            //fixed_update_raycast_test(engine);
            fixed_update_kinematic_test(engine);

            (void)engine;
        }


    }
}
