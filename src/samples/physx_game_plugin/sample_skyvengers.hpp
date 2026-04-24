#include <hamilton/tasy_spatial.hpp>

namespace sky
{
    tasy::entity player;
    tasy::entity floor;
    tasy::entity happy_cube_Dyn;
    tasy::entity happy_column_Sta;

    namespace kinematic
    {
        // GLOBALS FOR KIN
        float speed_kin = 20.0f; // m/s
        float rot_speed_kin = 15.0f; // m/s
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;
        float final_height = 1.0f; // meters // the height I want the model to have 

        float speed_kin_vel = 1.0f; // m/s
        float rot_speed_kin_vel = 2.0f; // m/s


        inline void init()
        {
            tasy::engine& engine = tasy::engine::get_engine();

// ===========================================================================================
// PLAYER
// ===========================================================================================
            player = engine.create_entity();
            engine.add_component_bundle_motion(
                player,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );

            //auto& render_player = engine.find_component<tasy::rendering_entity>(player);
            //engine.toggle_rendering_entity_visibility(player);
            engine.add_component_bundle_rendering_entity_aabb(player, {"assets/3D/plane.mesh"});
            auto aabb_player = engine.get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            // Set rb parameters
            tasy::rigidbody_kinematic rb_kinematic = tasy::make_rigidbody_kinematic_default();
            rb_kinematic.linear_damping_coef = linear_damping_coef;
            rb_kinematic.angular_damping_coef = angular_damping_coef;
            engine.add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            engine.add_component<tasy::collider_box>(player, tasy::make_collider_box_default());
            auto& coll_box_player = engine.find_component<tasy::collider_box>(player);
            engine.emplace_component<tasy::collider_autofit>(player);
            std::cout << "player collider half: " << coll_box_player.half_extends << std::endl;
            std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            // Set a position for the player
            auto& pos_player = engine.find_component<tasy::position>(player);
            pos_player.pos.y() = 2.0f;


            std::cout << "---END PLAYER---" << std::endl;
// ===========================================================================================
// ENVIROMENT 
// ===========================================================================================
            // STATIC FLOOR
            floor = engine.create_entity();
            engine.add_component_bundle_transform(
                floor,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            auto [render, node, aabb_floor] = engine.add_component_bundle_rendering_entity_aabb(floor, {"cube.mesh"});
            auto& scale_floor = engine.find_component<tasy::scale>(floor);
            //auto aabb_floor = engine.get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor.box << std::endl;
            scale_floor.scale /= aabb_floor.box.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 100.0f, 1.0f, 100.0f };
            std::cout << "floor current size: " << scale_floor.scale * aabb_floor.box << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor, tasy::make_rigidbody_static_default());

            engine.add_component<tasy::collider_box>(floor,{ aabb_floor.box * scale_floor.scale / 2.0f });
            auto& coll_box_floor = engine.find_component<tasy::collider_box>(floor);
            std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine.find_component<tasy::position>(floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;
        }

        inline void fixed_update() {
            tasy::engine& engine = tasy::engine::get_engine();

            std::cout << "---fu---" << std::endl;
            auto aabb_player = engine.get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            auto& box_player = engine.find_component<tasy::collider_box>(player);
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;// aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;
            std::cout << "player collider box: " << box_player.half_extends << std::endl;

            std::cout << "---end---" << std::endl;


            // Gravity
            //auto& acc_player = engine.find_component<tasy::acceleration>(player);
            //acc_player.linear += { 0.0f, -9.8f, 0.0f };

            auto& ori = engine.find_component<tasy::orientation>(player);
            //auto& vel = engine.find_component<tasy::velocity>(player);
            auto& acc = engine.find_component<tasy::acceleration>(player);

            tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
            acc.linear += -forward * 12.0f;
            //std::cout << "acc ? " << acc.linear << std::endl;
            

            (void)engine;
        }

    /// VELOCITY ORIENTED MOTION ============================================================================================
        namespace velocity
        {
            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                //auto& acc = engine.find_component<tasy::acceleration>(player);
                auto& vel = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));
                (void)right;
                (void)up;

                if (engine.get_key(tasy::input::Key::W)) {
                    vel.angular_body.x() = -rot_speed_kin_vel/2.0f;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    vel.angular_body.x() = rot_speed_kin_vel/2.0f;
                }
                
                if (engine.get_key(tasy::input::Key::A)) {
                    vel.angular_body.z() = rot_speed_kin_vel;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    vel.angular_body.z() = -rot_speed_kin_vel;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    vel.linear += -forward * speed_kin_vel;
                }

                if (engine.get_key(tasy::input::Left)) {
                    vel.angular_world.y() = rot_speed_kin_vel;
                }
                if (engine.get_key(tasy::input::Right)) {
                    vel.angular_world.y() = -rot_speed_kin_vel;
                }
            }
        }

        /// <summary>
        /// ACCELERATION ORIENTED MOTION ============================================================================================
        /// </summary>
        namespace acceleration
        {
            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& acc = engine.find_component<tasy::acceleration>(player);
                //auto& vel = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));
                (void)right;
                (void)up;

                if (engine.get_key(tasy::input::Key::W)) {
                    acc.angular_body.x() = -rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    acc.angular_body.x() = rot_speed_kin;
                }

                if (engine.get_key(tasy::input::Key::A)) {
                    acc.angular_body.z() = rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    acc.angular_body.z() = -rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    acc.linear += -forward * 3.0f * speed_kin;
                    //std::cout << "acc ? " << acc.linear << std::endl;
                }

                if (engine.get_key(tasy::input::Left)) {
                    acc.angular_world.y() = rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Right)) {
                    acc.angular_world.y() = -rot_speed_kin;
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

        inline void init() 
        {
            tasy::engine& engine = tasy::engine::get_engine();

    // ===========================================================================================
    // PLAYER
    // ===========================================================================================
            player = engine.create_entity();
            engine.add_component_bundle_transform(
                player,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            //auto& render_player = engine.find_component<tasy::rendering_entity>(player);
            //engine.toggle_rendering_entity_visibility(player);
            engine.add_component_bundle_rendering_entity_aabb(player, {"assets/3D/plane.mesh"});
            auto aabb_player = engine.get_AABB_size(player);
            std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(player);
            std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            std::cout << "scale / float player: " << scale_player.scale << std::endl;
            std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            // Set rb parameters
// RIGIDBODY DYNAMIC
            auto rb_dynamic = tasy::make_rigidbody_dynamic_default();
            rb_dynamic.linear_damping_coef = linear_damping_coef;
            rb_dynamic.angular_damping_coef = angular_damping_coef;
            engine.add_component<tasy::rigidbody_dynamic>(player, rb_dynamic);

            // Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            engine.add_component<tasy::collider_box>(player, tasy::make_collider_box_default());
            auto& coll_box_player = engine.find_component<tasy::collider_box>(player);
            std::cout << "player collider half: " << coll_box_player.half_extends << std::endl;
            std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

            // Set a position for the player
            auto& pos_player = engine.find_component<tasy::position>(player);
            pos_player.pos.y() = 2.0f;


            std::cout << "---END PLAYER---" << std::endl;
// ===========================================================================================
// ENVIROMENT 
// ===========================================================================================
            // STATIC FLOOR
            floor = engine.create_entity();
            engine.add_component_bundle_transform(
                floor,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            engine.add_component_bundle_rendering_entity_aabb(floor, {"cube.mesh"});
            auto& scale_floor = engine.find_component<tasy::scale>(floor);
            auto aabb_floor = engine.get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 100.0f, 1.0f, 100.0f };
            std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor, tasy::make_rigidbody_static_default());
            engine.add_component<tasy::collider_box>(floor, tasy::make_collider_box_default());
            auto& coll_box_floor = engine.find_component<tasy::collider_box>(floor);
            std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine.find_component<tasy::position>(floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;
        }


    /// FORCE ORIENTED MOTION ============================================================================================
        namespace forces
        {
            float force_mag = 60.0f;

            inline void fixed_update() {
                tasy::engine& engine = tasy::engine::get_engine();

                //auto& ori = engine.find_component<tasy::orientation>(player);
                //tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                //engine.add_force(player, - forward * force_mag, tasy::force_mode::FORCE);

                (void)engine;
            }

            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                //auto& acc = engine.find_component<tasy::acceleration>(player);
                //auto& vel = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));


                if (engine.get_key(tasy::input::Key::W)) {
                    engine.add_force(player, forward * force_mag, tasy::force_mode::FORCE);
                    //std::cout << "force" << std::endl;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    engine.add_force(player, -forward * force_mag, tasy::force_mode::FORCE);
                }
                // Strafe
                if (engine.get_key(tasy::input::Key::A)) {
                    engine.add_force(player, right * force_mag, tasy::force_mode::FORCE);

                }
                if (engine.get_key(tasy::input::Key::D)) {
                    engine.add_force(player, -right * force_mag, tasy::force_mode::FORCE);

                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    engine.add_force(player, up * force_mag, tasy::force_mode::FORCE);
                }

                if (engine.get_key(tasy::input::Left)) {
                    engine.add_torque(player, up * force_mag, tasy::force_mode::FORCE);

                }
                if (engine.get_key(tasy::input::Right)) {
                    engine.add_torque(player, -up * force_mag, tasy::force_mode::FORCE);

                }

            }
        }

    /// VELOCITY ORIENTED MOTION ============================================================================================
        namespace velocity
        {

            inline void fixed_update() {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& vel_k = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);

                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                vel_k.linear += forward * 2.0f;

                (void)engine;
            }

            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                //auto& acc = engine.find_component<tasy::acceleration>(player);
                auto& vel = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));

                if (engine.get_key(tasy::input::Key::W)) {
                    vel.linear = forward * speed_kin;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    vel.linear = -forward * speed_kin;
                }
                // Strafe
                if (engine.get_key(tasy::input::Key::A)) {
                    vel.linear = right * speed_kin;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    vel.linear = -right * speed_kin;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    vel.linear = up * jump_kin;
                }

                if (engine.get_key(tasy::input::Left)) {
                    vel.angular_world.y() = rot_speed_kin / 5.0f;
                }
                if (engine.get_key(tasy::input::Right)) {
                    vel.angular_world.y() = -rot_speed_kin / 5.0f;
                }
            }
        }

    }
}