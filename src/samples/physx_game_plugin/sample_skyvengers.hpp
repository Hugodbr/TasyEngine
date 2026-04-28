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
                tasy::vec3_f32::zero,
                tasy::quaternion_f32::identity,
                tasy::vec3_f32::one,
                tasy::vec3_f32::zero,
                tasy::vec3_f32::zero
            );

            engine.add_component_bundle_rendering_entity_aabb(player, { "assets/3D/plane.mesh" });
            engine.scale_proportionally_to_width(player, 2.0f);

            // Set rb parameters
            tasy::rigidbody_kinematic rb_kinematic = tasy::make_rigidbody_kinematic_default();
            rb_kinematic.linear_damping_coef = linear_damping_coef;
            rb_kinematic.angular_damping_coef = angular_damping_coef;
            engine.add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Collider box created without passing parameters creates box of AABB size * SCALE => current box size
            engine.add_component<tasy::collider_box>(player, tasy::make_collider_box_default());
            engine.emplace_component<tasy::collider_autofit>(player);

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
            auto [render, node, aabb_floor] = engine.add_component_bundle_rendering_entity_aabb(floor, { "cube.mesh" });
            auto& scale_floor = engine.find_component<tasy::scale>(floor);
            //auto aabb_floor = engine.get_AABB_size(floor);
            std::cout << "aabb floor original: " << aabb_floor.box << std::endl;
            scale_floor.scale /= aabb_floor.box.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 100.0f, 1.0f, 100.0f };
            std::cout << "floor current size: " << scale_floor.scale * aabb_floor.box << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor, tasy::make_rigidbody_static_default());

            engine.add_component<tasy::collider_box>(floor, { aabb_floor.box * scale_floor.scale / 2.0f });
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


            // Gravity
            //auto& acc_player = engine.find_component<tasy::acceleration>(player);
            //acc_player.linear += { 0.0f, -9.8f, 0.0f };

            auto& ori = engine.find_component<tasy::orientation>(player);
            //auto& vel = engine.find_component<tasy::velocity>(player);
            auto& acc = engine.find_component<tasy::acceleration>(player);

            tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
            acc.linear += -forward * 12.0f;
            //std::cout << "acc ? " << acc.linear << std::endl;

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
                    vel.angular_body.x() = -rot_speed_kin_vel / 2.0f;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    vel.angular_body.x() = rot_speed_kin_vel / 2.0f;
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
}