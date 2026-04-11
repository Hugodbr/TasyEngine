#include <hamilton/tasy_spatial.hpp>

namespace angry 
{
    tasy::entity player;
    tasy::entity happy_cube_Dyn;
    tasy::entity floor;
    tasy::entity column;

    namespace kinematic 
    {
        // GLOBALS FOR KIN
        float speed_kin = 1.0f; // m/s
        float rot_speed_kin = 5.0f; // m/s
        float jump_kin = 5.0f; // impulse => m/s
        float linear_damping_coef = 0.05f; // 0 => 100% damping
        float angular_damping_coef = 0.05f;
        float final_height = 1.0f; // meters // the height I want the model to have 

        float acc_kin = 15.0f; //     m/s^2
        float rot_acc_kin = 15.0f; //  m/s^2

        inline void init(tasy::engine* engine) 
        {
            // ===========================================================================================
            // PLAYER
            // ===========================================================================================
            player = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(player, "Sinbad.mesh");

// SCALING MODEL
            auto aabb_player = engine->get_AABB_size(player);
            //std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            //std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            //std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            //std::cout << "scale / float player: " << scale_player.scale << std::endl;
            //std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

// RIGIDBODY KINEMATIC
            // Set rb parameters and add cmp
            tasy::rigidbody_kinematic rb_kinematic = tasy::make_rigidbody_kinematic_default();
            rb_kinematic.linear_damping_coef = linear_damping_coef;
            rb_kinematic.angular_damping_coef = angular_damping_coef;
            engine->add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Set a position for the player
            auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            pos_player.pos.y() = 2.0f;

// ============================
// DIFFERENT COLLIDERS EXAMPLES
// ============================

// COLLIDER BOX
        // option 1
            //tasy::collider_box cb = tasy::make_collider_box_default();
            //cb.half_extends = { 1.0f, 1.0f, 1.0f };
            //engine->add_component<tasy::collider_box>(player, cb);
        // option 2 : entity size
            engine->add_component<tasy::collider_box>(player);
        // DEBUG SIZE:
            //auto& coll_box_player = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            //std::cout << "player collider: " << coll_box_player.half_extends << std::endl;
            //std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

// COLLIDER SPHERE
        // option 1
            //tasy::collider_sphere cs = tasy::make_collider_sphere_default();
            //engine->add_component<tasy::collider_sphere>(player, cs);
        // option 2 : entity size
            //engine->add_component<tasy::collider_sphere>(player);
        // DEBUG SIZE:
            //auto& cs_player = engine->find_component<tasy::collider_sphere>(tasy::ecs::SPHERE_COLLIDER_CMP_ID, player);
            //std::cout << "player collider sphere: " << cs_player.radius << std::endl;

// COLLIDER CAPSULE
        // option 1
            //tasy::collider_capsule cc = tasy::make_collider_capsule_default();
            //engine->add_component<tasy::collider_capsule>(player, cc);
        // option 2 : entity size
            //engine->add_component<tasy::collider_capsule>(player);
        // DEBUG SIZE:
            //auto& cc_player = engine->find_component<tasy::collider_capsule>(tasy::ecs::CAPSULE_COLLIDER_CMP_ID, player);
            //std::cout << "player collider capsule: " << cc_player.radius << std::endl;
            //std::cout << "player collider height: " << cc_player.half_height << std::endl;

// MATERIAL (no material component => default material in physics)
            //engine->add_component<tasy::physics_material>(player);
            //auto& material_player = engine->find_component<tasy::physics_material>(tasy::ecs::PHYSICS_MATERIAL_CMP_ID, player);
            //material_player.restitution = 1.0f;

            std::cout << "---END PLAYER---" << std::endl;

// ===========================================================================================
// ENVIROMENT 
// ===========================================================================================
            // STATIC FLOOR
            floor = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(floor, "cube.mesh");
            auto& scale_floor = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, floor);
            auto aabb_floor = engine->get_AABB_size(floor);
            //std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 10.0f, 1.0f, 10.0f };
            //std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine->add_component<tasy::rigidbody_static>(floor);
            engine->add_component<tasy::collider_box>(floor);
            //auto& coll_box_floor = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, floor);
            //std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            //std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;

            // STATIC COLUMN
            column = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(column, "cube.mesh");
            auto& scale_column = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, column);
            auto aabb_column = engine->get_AABB_size(column);
            //std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "column: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            //std::cout << "column current size: " << column_size << std::endl;
            engine->add_component<tasy::rigidbody_static>(column);
            engine->add_component<tasy::collider_box>(column);
            auto& pos_column = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, column);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;

            std::cout << "---END COLUMN---" << std::endl;
        }

        inline void fixed_update(tasy::engine* engine) {
            // Gravity
            auto& acc_player = engine->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
            acc_player.linear += { 0.0f, -9.8f, 0.0f };
        }


    /// VELOCITY ORIENTED MOTION ============================================================================================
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

        
    /// ACCELERATION ORIENTED MOTION ============================================================================================
        namespace acceleration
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
                    acc.linear = forward * acc_kin;
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    acc.linear = -forward * acc_kin;
                }
                // Strafe
                if (eng->get_key(tasy::input::Key::A)) {
                    acc.linear = right * acc_kin;
                }
                if (eng->get_key(tasy::input::Key::D)) {
                    acc.linear = -right * acc_kin;
                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    vel.linear = up * jump_kin;
                }

                if (eng->get_key(tasy::input::Left)) {
                    acc.angular_world.y() = rot_acc_kin;
                }
                if (eng->get_key(tasy::input::Right)) {
                    acc.angular_world.y() = -rot_acc_kin;
                }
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
        // GLOBALS FOR KIN
        float speed_kin = 1.0f; // m/s
        float rot_speed_kin = 5.0f; // m/s
        float jump_kin = 5.0f; // impulse => m/s
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;
        float final_height = 1.0f; // meters // the height I want the model to have 

        inline void init(tasy::engine* engine) {

            //// DYNAMIC
            player = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(player, "Sinbad.mesh");
            //engine->toggle_rendering_entity_visibility(player);
            auto aabb_player = engine->get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            final_height = 1.0f; // the height I want the model to have 
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;


            auto rb_dynamic = tasy::make_rigidbody_dynamic_default();
            rb_dynamic.linear_damping_coef = 0.1f;
            rb_dynamic.angular_damping_coef = 0.1f;
            engine->add_component<tasy::rigidbody_dynamic>(player, rb_dynamic);

            // ============================
            // DIFFERENT COLLIDERS EXAMPLES
            // ============================
            
            // COLLIDER BOX
            // option 1
            //tasy::collider_box cb = tasy::make_collider_box_default();
            //engine->add_component<tasy::collider_box>(player, cb);
            // option 2 : entity size
            engine->add_component<tasy::collider_box>(player);
            // DEBUG SIZE:
            //auto& coll_box_player = engine->find_component<tasy::collider_box>(tasy::ecs::BOX_COLLIDER_CMP_ID, player);
            //std::cout << "player collider: " << coll_box_player.half_extends << std::endl;
            //std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            // COLLIDER SPHERE
            // option 1
            //tasy::collider_sphere cs = tasy::make_collider_sphere_default();
            //engine->add_component<tasy::collider_sphere>(player, cs);
            // option 2 : entity size
            //engine->add_component<tasy::collider_sphere>(player);
            // DEBUG SIZE:
            //auto& cs_player = engine->find_component<tasy::collider_sphere>(tasy::ecs::SPHERE_COLLIDER_CMP_ID, player);
            //std::cout << "player collider sphere: " << cs_player.radius << std::endl;

            // COLLIDER CAPSULE
            // option 1
            //tasy::collider_capsule cc = tasy::make_collider_capsule_default();
            //engine->add_component<tasy::collider_capsule>(player, cc);
            // option 2 : entity size
            //engine->add_component<tasy::collider_capsule>(player);

            // DEBUG SIZE:
            //auto& cc_player = engine->find_component<tasy::collider_capsule>(tasy::ecs::CAPSULE_COLLIDER_CMP_ID, player);
            //std::cout << "player collider capsule: " << cc_player.radius << std::endl;
            //std::cout << "player collider height: " << cc_player.half_height << std::endl;

            //engine->add_component<tasy::physics_material>(player);
            //auto& material_player = engine->find_component<tasy::physics_material>(tasy::ecs::PHYSICS_MATERIAL_CMP_ID, player);
            //material_player.restitution = 1.0f;
            // Set an initial position (position for the center of the entity)
            auto& pos_player = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, player);
            pos_player.pos.y() = 2.0f;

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
            column = engine->create_entity_with_transform();
            engine->add_component<tasy::rendering_entity>(column, "cube.mesh");
            auto& scale_column = engine->find_component<tasy::scale>(tasy::ecs::SCALE_CMP_ID, column);
            auto aabb_column = engine->get_AABB_size(column);
            std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "column: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            std::cout << "column current size: " << column_size << std::endl;
            engine->add_component<tasy::rigidbody_static>(column);
            engine->add_component<tasy::collider_box>(column);
            auto& pos_column = engine->find_component<tasy::position>(tasy::ecs::POSITION_CMP_ID, column);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;

            std::cout << "---END COLUMN---" << std::endl;
        
            //engine->update_physics();
            //engine->lock_rb_dynamic_axis(angry::player, true, tasy::Axis_Lock::LOCK_ANGULAR_X);
            //engine->lock_rb_dynamic_axis(angry::player, true, tasy::Axis_Lock::LOCK_ANGULAR_Z);
        }

        inline void fixed_update(tasy::engine* engine) {
            //auto& vel_k = engine->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
            //vel_k.linear.y() = -0.5f;
            (void)engine;
        }

        /// <summary>
        /// FORCE ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace forces
        {
            float force_mag = 60.0f;


            inline void update_input(tasy::engine* eng) 
            {

                //auto& acc = eng->find_component<tasy::acceleration>(tasy::ecs::ACCELERATION_CMP_ID, player);
                //auto& vel = eng->find_component<tasy::velocity>(tasy::ecs::VELOCITY_CMP_ID, player);
                auto& ori = eng->find_component<tasy::orientation>(tasy::ecs::ORIENTATION_CMP_ID, player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));


                if (eng->get_key(tasy::input::Key::W)) {
                    eng->add_force(player, forward * force_mag, tasy::force_mode::FORCE);
                }
                if (eng->get_key(tasy::input::Key::S)) {
                    eng->add_force(player, -forward * force_mag, tasy::force_mode::FORCE);
                }
                // Strafe
                if (eng->get_key(tasy::input::Key::A)) {
                    eng->add_force(player, right * force_mag, tasy::force_mode::FORCE);

                }
                if (eng->get_key(tasy::input::Key::D)) {
                    eng->add_force(player, -right * force_mag, tasy::force_mode::FORCE);

                }
                if (eng->get_key(tasy::input::Key::Space)) {
                    //vel.linear = up * jump_kin;
                }

                if (eng->get_key(tasy::input::Left)) {
                    eng->add_torque(player, up * force_mag, tasy::force_mode::FORCE);

                }
                if (eng->get_key(tasy::input::Right)) {
                    eng->add_torque(player, -up * force_mag, tasy::force_mode::FORCE);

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