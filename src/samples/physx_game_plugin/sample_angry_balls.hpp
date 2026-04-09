#include <hamilton/tasy_spatial.hpp>

namespace angry 
{
    tasy::entity player;
    tasy::entity happy_cube_Dyn;
    tasy::entity floor;
    tasy::entity happy_column_Sta;

    namespace kinematic 
    {
        // GLOBALS FOR KIN
        float speed_kin = 1.0f; // m/s
        float rot_speed_kin = 5.0f; // m/s
        float jump_kin = 5.0f; // impulse => m/s
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;
        float final_height = 1.0f; // meters // the height I want the model to have 

        inline void init(tasy::engine* engine) 
        {

            // ===========================================================================================
            // PLAYER
            // ===========================================================================================
            player = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(player, "Sinbad.mesh");
            auto aabb_player = engine->get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            // Set rb parameters
            auto rb_kinematic = tasy::rigidbody_kinematic();
            rb_kinematic.linear_damping_coef = linear_damping_coef;
            rb_kinematic.angular_damping_coef = angular_damping_coef;
            engine->add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            engine->add_component<tasy::collider_box>(player);
            auto& coll_box_player = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            std::cout << "player collider half: " << coll_box_player.half_extends << std::endl;
            std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            // Set a position for the player
            auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            pos_player.pos.y() = 2.0f;


            std::cout << "---END PLAYER---" << std::endl;
            // ===========================================================================================
            // ENVIROMENT 
            // ===========================================================================================
            // STATIC FLOOR
            floor = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(floor, "cube.mesh");
            auto& scale_floor = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            auto aabb_floor = engine->get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 10.0f, 1.0f, 10.0f };
            std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine->add_component<tasy::rigidbody_static>(floor);
            engine->add_component<tasy::collider_box>(floor);
            auto& coll_box_floor = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, floor);
            std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;

            // STATIC COLUMN
            happy_column_Sta = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(happy_column_Sta, "cube.mesh");
            auto& scale_column = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, happy_column_Sta);
            auto aabb_column = engine->get_AABB_size(happy_column_Sta);
            std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "column: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            std::cout << "column current size: " << column_size << std::endl;
            engine->add_component<tasy::rigidbody_static>(happy_column_Sta);
            engine->add_component<tasy::collider_box>(happy_column_Sta);
            auto& pos_column = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_column_Sta);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;

            std::cout << "---END COLUMN---" << std::endl;
        }

        inline void fixed_update(tasy::engine* engine) {
            // Gravity
            auto& acc_player = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
            acc_player.linear += { 0.0f, -9.8f, 0.0f };
        }

        /// <summary>
                /// VELOCITY ORIENTED MOTION ============================================================================================
                /// </summary>
        namespace velocity
        {
            inline void update_input(tasy::engine* eng) 
            {
                auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));

                
                if (eng->get_key(tasy::input::Key::W)) {
                    vel.linear = forward * speed_kin;
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    vel.linear = -forward * speed_kin;
                }
                // Strafe
                if (eng->get_key(tasy::input::Key::A)) {
                    vel.linear = right * speed_kin;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    vel.linear = -right * speed_kin;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    vel.linear = up * jump_kin;
                }

                if (eng->get_key(tasy::input::Left)) {
                    acc.angular_world.y() = rot_speed_kin;
                }
                if (eng->get_key(tasy::input::Right)) {
                    acc.angular_world.y() = -rot_speed_kin;
                }
            }
        }

        /// <summary>
        /// ACCELERATION ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace acceleration
        {
            inline void update_input(tasy::engine* eng)
            {
                if (eng->get_key(tasy::input::Key::W)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.x() = 10.0f;
                    //acc.angular_body.x() = 10.0f;

                    //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    //vel_k.linear.y() = 1.0f;
                    //vel_k.angular_world.y() = 0.1f;
                    //vel_k.angular_body.x() = 1.0f;

                    //eng->add_torque(player, { 0.0f, 0.0f, -1.0f }, tasy::force_mode::FORCE);

                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * 1.0f;


                    // get forward for the current orientation
                    // acc.lienar = forward * acc_mag
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.x() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 0.0f, 1.0f }, tasy::force_mode::FORCE);
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * -1.0f;
                }
                if (eng->get_key(tasy::input::Key::A)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = 5.0f;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = 10.0f;
                    //eng->add_torque(player, { 0.0f, -1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = -5.0f;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    //auto& acc = eng->find_component<tasy::velocity>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.y() = 50.0f;
                    //eng->add_force(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::VELOCITY);
                }


                if (eng->get_key(tasy::input::Up)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = 5.0f;
                }
                if (eng->get_key(tasy::input::Down)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = -5.0f;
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
        }
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    namespace dynamic 
    {
        inline void init(tasy::engine* engine) {

            //// KINEMATIC
            player = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(player, "Sinbad.mesh");
            auto aabb_player = engine->get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            float final_height = 1.0f; // the height I want the model to have 
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;


            auto rb_kinematic = tasy::rigidbody_kinematic();
            //auto rb_kinematic = tasy::rigidbody_dynamic();
            rb_kinematic.linear_damping_coef = 0.1f;
            rb_kinematic.angular_damping_coef = 0.1f;
            engine->add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);
            //engine->add_component<tasy::rigidbody_dynamic>(player, rb_kinematic);
            //tasy::collider_box cb_k;
            //engine->add_component<tasy::collider_box>(player, cb_k);
            engine->add_component<tasy::collider_box>(player);
            auto& coll_box_player = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            std::cout << "player collider: " << coll_box_player.half_extends << std::endl;
            std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;
            auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            pos_player.pos.y() = 2.0f;

            //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
            //vel_k.linear.y() = -0.5f;

            //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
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
            //auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_cube_Dyn);
            //pos_player.pos.y() = 3.0f;

            // STATIC
            floor = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(floor, "cube.mesh");
            auto& scale_floor = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            auto aabb_floor = engine->get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "cube: scale / float: = " << scale_floor.scale << std::endl;
            scale_floor.scale *= tasy::vec3_f32{ 10.0f, 1.0f, 10.0f };
            std::cout << "columncurrent size: " << scale_floor.scale * aabb_floor << std::endl;
            engine->add_component<tasy::rigidbody_static>(floor);
            //engine->add_component<tasy::rigidbody_dynamic>(floor);
            //tasy::collider_box cb_s;
            //cb_s.half_extends = tasy::vec3_f32::one * 0.5f;
            engine->add_component<tasy::collider_box>(floor);
            auto& coll_box_floor = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, floor);
            std::cout << "floor static 1 collider: " << coll_box_floor.half_extends << std::endl;
            std::cout << "floor static 1 collider2x: " << coll_box_floor.half_extends * 2 << std::endl;
            auto& pos_floor = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            pos_floor.pos.y() = -0.5f;

            // STATIC 2
            happy_column_Sta = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(happy_column_Sta, "cube.mesh");
            auto& scale_column = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, happy_column_Sta);
            auto aabb_column = engine->get_AABB_size(happy_column_Sta);
            std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "cube: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            std::cout << "columncurrent size: " << column_size << std::endl;
            engine->add_component<tasy::rigidbody_static>(happy_column_Sta);
            engine->add_component<tasy::collider_box>(happy_column_Sta);
            auto& pos_column = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, happy_column_Sta);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;



            //auto* vel = &engine->find_component_ok<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, happy_cube);
        }

        inline void fixed_update(tasy::engine* engine) {
            auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
            vel_k.linear.y() = -0.5f;
            (void)engine;
        }

        /// <summary>
        /// FORCE ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace forces
        {
            inline void update_input(tasy::engine* eng) {
                //return state. true if pressed
                if (eng->get_key(tasy::input::Key::W)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.x() = 10.0f;
                    //acc.angular_body.x() = 10.0f;

                    //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    //vel_k.linear.y() = 1.0f;
                    //vel_k.angular_world.y() = 0.1f;
                    //vel_k.angular_body.x() = 1.0f;

                    //eng->add_torque(player, { 0.0f, 0.0f, -1.0f }, tasy::force_mode::FORCE);

                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * 1.0f;


                    // get forward for the current orientation
                    // acc.lienar = forward * acc_mag
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.x() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 0.0f, 1.0f }, tasy::force_mode::FORCE);
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * -1.0f;
                }
                if (eng->get_key(tasy::input::Key::A)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = 5.0f;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = 10.0f;
                    //eng->add_torque(player, { 0.0f, -1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = -5.0f;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    //auto& acc = eng->find_component<tasy::velocity>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.y() = 50.0f;
                    //eng->add_force(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::VELOCITY);
                }


                if (eng->get_key(tasy::input::Up)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = 5.0f;
                }
                if (eng->get_key(tasy::input::Down)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = -5.0f;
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
        }

        /// <summary>
        /// ACCELERATION ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace acceleration 
        {
            inline void update_input(tasy::engine* eng) 
            {
                if (eng->get_key(tasy::input::Key::W)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.x() = 10.0f;
                    //acc.angular_body.x() = 10.0f;

                    //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    //vel_k.linear.y() = 1.0f;
                    //vel_k.angular_world.y() = 0.1f;
                    //vel_k.angular_body.x() = 1.0f;

                    //eng->add_torque(player, { 0.0f, 0.0f, -1.0f }, tasy::force_mode::FORCE);

                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * 1.0f;


                    // get forward for the current orientation
                    // acc.lienar = forward * acc_mag
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.x() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 0.0f, 1.0f }, tasy::force_mode::FORCE);
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * -1.0f;
                }
                if (eng->get_key(tasy::input::Key::A)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = 5.0f;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = 10.0f;
                    //eng->add_torque(player, { 0.0f, -1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = -5.0f;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    //auto& acc = eng->find_component<tasy::velocity>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.y() = 50.0f;
                    //eng->add_force(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::VELOCITY);
                }


                if (eng->get_key(tasy::input::Up)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = 5.0f;
                }
                if (eng->get_key(tasy::input::Down)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = -5.0f;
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
        }

        /// <summary>
        /// VELOCITY ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace velocity 
        {
            inline void update_input(tasy::engine* eng) 
            {
                if (eng->get_key(tasy::input::Key::W)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.x() = 10.0f;
                    //acc.angular_body.x() = 10.0f;

                    //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    //vel_k.linear.y() = 1.0f;
                    //vel_k.angular_world.y() = 0.1f;
                    //vel_k.angular_body.x() = 1.0f;

                    //eng->add_torque(player, { 0.0f, 0.0f, -1.0f }, tasy::force_mode::FORCE);

                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * 1.0f;


                    // get forward for the current orientation
                    // acc.lienar = forward * acc_mag
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.x() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 0.0f, 1.0f }, tasy::force_mode::FORCE);
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                    auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                    tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                    //acc.linear = forward * 5.0f;
                    vel.linear = forward * -1.0f;
                }
                if (eng->get_key(tasy::input::Key::A)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = -10.0f;
                    //eng->add_torque(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = 5.0f;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.angular_body.y() = 10.0f;
                    //eng->add_torque(player, { 0.0f, -1.0f, 0.0f }, tasy::force_mode::FORCE);
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.linear.x() = -5.0f;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    //auto& acc = eng->find_component<tasy::velocity>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    //acc.linear.y() = 50.0f;
                    //eng->add_force(player, { 0.0f, 1.0f, 0.0f }, tasy::force_mode::VELOCITY);
                }


                if (eng->get_key(tasy::input::Up)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = 5.0f;
                }
                if (eng->get_key(tasy::input::Down)) {
                    auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                    acc.angular_world.y() = -5.0f;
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
        }

    }
}