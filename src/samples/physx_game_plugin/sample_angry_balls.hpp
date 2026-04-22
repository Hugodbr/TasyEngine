#include <hamilton/tasy_spatial.hpp>
#include <unordered_map>

namespace angry 
{
    tasy::entity player;
    tasy::entity floor;
    tasy::entity column;

    std::unordered_map<tasy::entity, std::string> entity_name{};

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
            engine.add_component_bundle_rendering_entity_aabb(player, {"Sinbad.mesh"});

// SCALING MODEL
            auto aabb_player = engine.get_AABB_size(player);
            //std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(player);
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
            engine.add_component<tasy::rigidbody_kinematic>(player, rb_kinematic);

            // Set a position for the player
            auto& pos_player = engine.find_component<tasy::position>(player);
            pos_player.pos.y() = 2.0f;

// ============================
// DIFFERENT COLLIDERS EXAMPLES FOR PLAYER
// ============================

// COLLIDER BOX
        // option 1
            //tasy::collider_box cb = tasy::make_collider_box_default();
            //cb.half_extends = { 1.0f, 1.0f, 1.0f };
            //engine.add_component<tasy::collider_box>(player, cb);
        // option 2 : entity size
            engine.add_component<tasy::collider_box>(player, tasy::collider_box{ aabb_player / 2.0f }); // divided by 2 because is HALF extends
        // DEBUG SIZE:
            //auto& coll_box_player = engine.find_component<tasy::collider_box>(player);
            //std::cout << "player collider: " << coll_box_player.half_extends << std::endl;
            //std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

// COLLIDER SPHERE
        // option 1
            //tasy::collider_sphere cs = tasy::make_collider_sphere_default();
            //engine.add_component<tasy::collider_sphere>(player, cs);
        // option 2 : entity size
            //engine.add_component<tasy::collider_sphere>(player);
        // DEBUG SIZE:
            //auto& cs_player = engine.find_component<tasy::collider_sphere>(player);
            //std::cout << "player collider sphere: " << cs_player.radius << std::endl;

// COLLIDER CAPSULE
        // option 1
            //tasy::collider_capsule cc = tasy::make_collider_capsule_default();
            //engine.add_component<tasy::collider_capsule>(player, cc);
        // option 2 : entity size
            //engine.add_component<tasy::collider_capsule>(player);
        // DEBUG SIZE:
            //auto& cc_player = engine.find_component<tasy::collider_capsule>(player);
            //std::cout << "player collider capsule: " << cc_player.radius << std::endl;
            //std::cout << "player collider height: " << cc_player.half_height << std::endl;

// MATERIAL (no material component => default material in physics)
            //engine.add_component<tasy::physics_material>(player);
            //auto& material_player = engine.find_component<tasy::physics_material>(player);
            //material_player.restitution = 1.0f;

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
            //std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 10.0f, 1.0f, 10.0f };
            //std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor, tasy::make_rigidbody_static_default());
            engine.add_component<tasy::collider_box>(floor, tasy::make_collider_box(aabb_floor * scale_floor.scale / 2.0f)); // divided by 2 because is HALF extends
            //auto& coll_box_floor = engine.find_component<tasy::collider_box>(floor);
            //std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            //std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine.find_component<tasy::position>(floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;

            // STATIC COLUMN
            column = engine.create_entity();
            engine.add_component_bundle_transform(
                column,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f }
            );
            engine.add_component_bundle_rendering_entity_aabb(column, {"cube.mesh"});
            auto& scale_column = engine.find_component<tasy::scale>(column);
            auto aabb_column = engine.get_AABB_size(column);
            //std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "column: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            //std::cout << "column current size: " << column_size << std::endl;
            engine.add_component<tasy::rigidbody_static>(column, tasy::make_rigidbody_static_default());
            engine.add_component<tasy::collider_box>(column, tasy::make_collider_box(column_size / 2.0f)); // divided by 2 because is HALF extends
            auto& pos_column = engine.find_component<tasy::position>(column);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;

            // SENSOR BOX FOR COLUMN
// option 1
            tasy::sensor_box sb = tasy::make_sensor_box_default();
            sb.half_extends = column_size / 2.0f; // divided by 2 because is HALF extends
            sb.half_extends += { 0.25f, 0.25f, 0.25f };
            engine.add_component<tasy::sensor_box>(column, sb);
            // option 2 : entity size
                //engine.add_component<tasy::sensor_box>(column);
            // DEBUG SIZE:
                //auto& sensor_box_column = engine.find_component<tasy::sensor_box>(column);
                //std::cout << "sensor_box_column sensor: " << sensor_box_column.half_extends << std::endl;
                //std::cout << "sensor_box_column sensor 2x: " << sensor_box_column.half_extends * 2 << std::endl;

            std::cout << "---END COLUMN---" << std::endl;
            std::cout << "Player: " << player << std::endl;
            std::cout << "Floor: " << floor << std::endl;
            std::cout << "Column: " << column << std::endl;
            entity_name.insert({ player, "Player" });
            entity_name.insert({ floor, "Floor" });
            entity_name.insert({ column, "Column" });
            std::cout << "---END INIT---" << std::endl;

        }

        inline void fixed_update() {
            tasy::engine& engine = tasy::engine::get_engine();

            // Gravity
            auto& acc_player = engine.find_component<tasy::acceleration>(player);
            acc_player.linear += { 0.0f, -9.8f, 0.0f };
        }


    /// VELOCITY ORIENTED MOTION ============================================================================================
        namespace velocity
        {
            inline void update_input() 
            {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& acc = engine.find_component<tasy::acceleration>(player);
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
                    acc.angular_world.y() = rot_speed_kin;
                }
                if (engine.get_key(tasy::input::Right)) {
                    acc.angular_world.y() = -rot_speed_kin;
                }
            }
        }

        
    /// ACCELERATION ORIENTED MOTION ============================================================================================
        namespace acceleration
        {
            inline void update_input()
            {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& acc = engine.find_component<tasy::acceleration>(player);
                auto& vel = engine.find_component<tasy::velocity>(player);
                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));

                if (engine.get_key(tasy::input::Key::W)) {
                    acc.linear = forward * acc_kin;
                }
                if (engine.get_key(tasy::input::Key::S)) {
                    acc.linear = -forward * acc_kin;
                }
                // Strafe
                if (engine.get_key(tasy::input::Key::A)) {
                    acc.linear = right * acc_kin;
                }
                if (engine.get_key(tasy::input::Key::D)) {
                    acc.linear = -right * acc_kin;
                }
                if (engine.get_key(tasy::input::Key::Space)) {
                    vel.linear = up * jump_kin;
                }

                if (engine.get_key(tasy::input::Left)) {
                    acc.angular_world.y() = rot_acc_kin;
                }
                if (engine.get_key(tasy::input::Right)) {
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
        // GLOBALS FOR DYNAMIC
        float speed_kin = 2.0f; // m/s
        float rot_speed_kin = 4.0f; // m/s
        float jump_kin = 5.0f; // impulse => m/s
        float linear_damping_coef = 0.1f; // 0 => 100% damping
        float angular_damping_coef = 0.1f;
        float final_height = 1.0f; // meters // the height I want the model to have

        // Material for player
        float restitution = 1.0f;
        float static_friction = 0.5f;
        float dynamic_friction = 0.5f;

        inline void init() 
        {
            tasy::engine& engine = tasy::engine::get_engine();

            player = engine.create_entity();
            engine.add_component_bundle_motion(
                player,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                tasy::make_velocity_default(),
                tasy::make_acceleration_default()
            );
            engine.add_component_bundle_rendering_entity_aabb(player, {"Sinbad.mesh"});

// SCALING MODEL
            auto aabb_player = engine.get_AABB_size(player);
            //std::cout << "aabb player: " << aabb_player << std::endl;
            auto& scale_player = engine.find_component<tasy::scale>(player);
            //std::cout << "original scale player: " << scale_player.scale << std::endl;
            // If I want it to have height 1
            // If scale.x = scale.y = scale.z the model has original proportions
            // The following operation on scale (scale/scalar) implies conserved porportions:
            //std::cout << "aabb_player.x(): " << aabb_player.x() << std::endl;
            scale_player.scale = scale_player.scale / aabb_player.x() * final_height; // aabb.x() * 2 means normalizing all components to x size and then scaling by 2 => x = 2
            //std::cout << "scale / float player: " << scale_player.scale << std::endl;
            //std::cout << "player box current size: " << scale_player.scale * aabb_player << std::endl;

            // Set a position for the player
            auto& pos_player = engine.find_component<tasy::position>(player);
            pos_player.pos.x() = -1.0f;
            pos_player.pos.y() = 2.0f;

// RIGIDBODY DYNAMIC
            auto rb_dynamic = tasy::make_rigidbody_dynamic_default();
            rb_dynamic.linear_damping_coef = linear_damping_coef;
            rb_dynamic.angular_damping_coef = angular_damping_coef;
            engine.add_component<tasy::rigidbody_dynamic>(player, rb_dynamic);

// ============================
// LOCK AXIS (ONLY FOR DYNAMIC)
// ============================
            engine.update_physics(); // -> make physics update now
            engine.lock_rb_dynamic_axis(angry::player, true, tasy::Axis_Lock::LOCK_ANGULAR_X);
            engine.lock_rb_dynamic_axis(angry::player, true, tasy::Axis_Lock::LOCK_ANGULAR_Z);

// ============================
// DIFFERENT COLLIDERS EXAMPLES
// ============================

    // COLLIDER BOX
        // option 1
             //tasy::collider_box cb = tasy::make_collider_box_default();
             //cb.half_extends = { 1.0f, 1.0f, 1.0f };
             //engine.add_component<tasy::collider_box>(player, cb);
        // option 2 : entity size
            engine.add_component<tasy::collider_box>(player, tasy::collider_box{ aabb_player / 2.0f }); // divided by 2 because is HALF extends
        // DEBUG SIZE:
            //auto& coll_box_player = engine.find_component<tasy::collider_box>(player);
            //std::cout << "player collider: " << coll_box_player.half_extends << std::endl;
            //std::cout << "player collider2x: " << coll_box_player.half_extends * 2 << std::endl;

    // COLLIDER SPHERE
        // option 1
            //tasy::collider_sphere cs = tasy::make_collider_sphere_default();
            //engine.add_component<tasy::collider_sphere>(player, cs);
        // option 2 : entity size
            //engine.add_component<tasy::collider_sphere>(player);
        // DEBUG SIZE:
            //auto& cs_player = engine.find_component<tasy::collider_sphere>(player);
            //std::cout << "player collider sphere: " << cs_player.radius << std::endl;

    // COLLIDER CAPSULE
        // option 1
            //tasy::collider_capsule cc = tasy::make_collider_capsule_default();
            //engine.add_component<tasy::collider_capsule>(player, cc);
        // option 2 : entity size
            //engine.add_component<tasy::collider_capsule>(player);
        // DEBUG SIZE:
            //auto& cc_player = engine.find_component<tasy::collider_capsule>(player);
            //std::cout << "player collider capsule: " << cc_player.radius << std::endl;
            //std::cout << "player collider height: " << cc_player.half_height << std::endl;

    // MATERIAL (no material component => default material in physics)
            engine.add_component<tasy::physics_material>(player, tasy::make_material_default());
            auto& material_player = engine.find_component<tasy::physics_material>(player);
            material_player.restitution = restitution;
            material_player.dynamic_friction = dynamic_friction;
            material_player.dynamic_friction = static_friction;

// ============================
// DIFFERENT SENSOR EXAMPLES
// ============================

    // SENSOR BOX
        // option 1
             tasy::sensor_box sb = tasy::make_sensor_box_default();
             sb.half_extends += { 0.5f, 0.5f, 0.5f };
             engine.add_component<tasy::sensor_box>(player, sb);
        // option 2 : entity size
            //engine.add_component<tasy::sensor_box>(player);
        // DEBUG SIZE:
            //auto& sensor_box_player = engine.find_component<tasy::sensor_box>(player);
            //std::cout << "player sensor: " << sensor_box_player.half_extends << std::endl;
            //std::cout << "player sensor 2x: " << sensor_box_player.half_extends * 2 << std::endl;

            std::cout << "---END PLAYER---" << std::endl;

// ===========================================================================================
// ENVIROMENT 
// ===========================================================================================
        // STATIC FLOOR
            floor = engine.create_entity();
            engine.add_component_bundle_motion(
                floor,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                tasy::make_velocity_default(),
                tasy::make_acceleration_default()
            );
            engine.add_component_bundle_rendering_entity_aabb(floor, {"cube.mesh"});
            auto& scale_floor = engine.find_component<tasy::scale>(floor);
            auto aabb_floor = engine.get_AABB_size(floor);
            //std::cout << "aabb floor original: " << aabb_floor << std::endl;
            scale_floor.scale /= aabb_floor.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "floor: scale / float: = " << scale_floor.scale << std::endl;
            // Since a box has no defined proportions, we can put scale values directly:
            scale_floor.scale *= tasy::vec3_f32{ 10.0f, 1.0f, 10.0f };
            //std::cout << "floor current size: " << scale_floor.scale * aabb_floor << std::endl;
            engine.add_component<tasy::rigidbody_static>(floor, tasy::make_rigidbody_static_default());
            engine.add_component<tasy::collider_box>(floor, tasy::collider_box{ aabb_floor / 2.0f });
            engine.add_component<tasy::sensor_box>(floor, tasy::make_sensor_box_default());
            //auto& coll_box_floor = engine.find_component<tasy::collider_box>(floor);
            //std::cout << "floor static collider half: " << coll_box_floor.half_extends << std::endl;
            //std::cout << "floor static collider2x: " << coll_box_floor.half_extends * 2 << std::endl;

            // Set a position for the floor
            auto& pos_floor = engine.find_component<tasy::position>(floor);
            pos_floor.pos.y() = -0.5f;

            std::cout << "---END FLOOR---" << std::endl;

    // STATIC COLUMN
            column = engine.create_entity();
            engine.add_component_bundle_motion(
                column,
                tasy::vec3_f32{ 0,0,0 },
                tasy::quaternion_f32::identity,
                tasy::vec3_f32{ 1.0f,1.0f,1.0f },
                tasy::make_velocity_default(),
                tasy::make_acceleration_default()
            );
            engine.add_component_bundle_rendering_entity_aabb(column, {"cube.mesh"});
            auto& scale_column = engine.find_component<tasy::scale>(column);
            auto aabb_column = engine.get_AABB_size(column);
            //std::cout << "aabb floor original: " << aabb_column << std::endl;
            scale_column.scale /= aabb_column.x(); // aabb.x() * 1 means normalizing all components to x size and then scaling by 1 => x = 1
            //std::cout << "column: scale / float: = " << scale_column.scale << std::endl;
            scale_column.scale *= tasy::vec3_f32{ 1.0f, 3.0f, 1.0f };
            tasy::vec3_f32 column_size = scale_column.scale * aabb_column;
            //std::cout << "column current size: " << column_size << std::endl;
            engine.add_component<tasy::rigidbody_static>(column, tasy::make_rigidbody_static_default());
            engine.add_component<tasy::collider_box>(column, tasy::collider_box{ column_size / 2.0f });
            auto& pos_column = engine.find_component<tasy::position>(column);
            pos_column.pos.y() = column_size.y() / 2.0f;
            pos_column.pos.x() = 1.5f;

        // SENSOR BOX FOR COLUMN
        // option 1
             tasy::sensor_box sb2 = tasy::make_sensor_box_default();
             sb2.half_extends = column_size / 2.0f; // divided by 2 because is HALF extends
             sb2.half_extends += { 0.5f, 0.0f, 0.5f };
             engine.add_component<tasy::sensor_box>(column, sb2);
        // option 2 : entity size
            //engine.add_component<tasy::sensor_box>(column);
        // DEBUG SIZE:
            //auto& sensor_box_column = engine.find_component<tasy::sensor_box>(column);
            //std::cout << "sensor_box_column sensor: " << sensor_box_column.half_extends << std::endl;
            //std::cout << "sensor_box_column sensor 2x: " << sensor_box_column.half_extends * 2 << std::endl;

             std::cout << "---END COLUMN---" << std::endl;
             std::cout << "Player: " << player << std::endl;
             std::cout << "Floor: " << floor << std::endl;
             std::cout << "Column: " << column << std::endl;
             entity_name.insert({ player, "Player" });
             entity_name.insert({ floor, "Floor" });
             entity_name.insert({ column, "Column" });
             std::cout << "---END INIT---" << std::endl;      

        }

        inline void fixed_update() 
        {
            tasy::engine& engine = tasy::engine::get_engine();

        // PLAYER
            if (engine.has_component<tasy::collision>(player)) {
                auto& player_coll_cmp = engine.find_component<tasy::collision>(player);

                for (size_t i = 0; i < player_coll_cmp.data.size_as(); ++i)
                {
                    //if (collision.other_entity == column) // si quiero solo con columna

                    switch (player_coll_cmp.data.at(i).contact_type) {
                        case (tasy::ContactType::CONTACT): // Colisiones normales de coliders
                            //std::cout << "Contact with: " << player_coll_cmp.data[i].other_entity << std::endl;
                            break;
                        default:
                            break;
                    }
                    
                }
            }

        // FLOOR
            if (engine.has_component<tasy::collision>(floor)) {
                auto& floor_coll_cmp = engine.find_component<tasy::collision>(floor);

                for (size_t i = 0; i < floor_coll_cmp.data.size_as(); ++i)
                {
                    switch (floor_coll_cmp.data.at(i).contact_type) {
                        case (tasy::ContactType::CONTACT): // Colisiones normales de coliders
                            //std::cout << "Contact with: " << floor_coll_cmp.data[i].other_entity << "this entity is: " << floor_coll_cmp.data[i].this_entity << std::endl;
                            //std::cout << "floor other entity: " << floor_coll_cmp.data[i].other_entity << std::endl;
                            break;
                        default:
                            break;

                    }
                }
            }

        // COLUMN
            if (engine.has_component<tasy::collision>(column)) {
                auto& column_coll_cmp = engine.find_component<tasy::collision>(column);

                //std::cout << "SIZE: " << column_coll_cmp.count << std::endl;

                for (size_t i = 0; i < column_coll_cmp.data.size_as(); ++i)
                {
                    switch (column_coll_cmp.data.at(i).contact_type) 
                    {
                    case (tasy::ContactType::CONTACT): // Colisiones normales de coliders
                        std::cout << "Contact with: " << entity_name.at(column_coll_cmp.data.at(i).other_entity) << " this entity reporting is: " << entity_name.at(column_coll_cmp.data.at(i).this_entity) << std::endl;
                        break;
                    case (tasy::ContactType::TRIGGER_ENTER):
                        std::cout << "Trigger entered by entity: " << entity_name.at(column_coll_cmp.data.at(i).other_entity) << std::endl;
                        break;
                    case (tasy::ContactType::TRIGGER_EXIT):
                        std::cout << "Trigger exit by entity: " << entity_name.at(column_coll_cmp.data.at(i).other_entity) << std::endl;
                        break;
                    }
                }
            }

                        
            (void)engine;
            //float damp1 = engine.engine_physics_engine.get_linear_damping(player);
            //std::cout << "physx damp? " << damp1 << std::endl;
            //auto& rb = engine.find_component<tasy::rigidbody_dynamic>(player);
            //std::cout << "cmp damp? " << rb.linear_damping_coef << std::endl;
        }

/// FORCE ORIENTED MOTION ============================================================================================
        namespace forces
        {
            float force_mag = 40.0f;


            inline void update_input() 
            {
                tasy::engine& engine = tasy::engine::get_engine();

                auto& ori = engine.find_component<tasy::orientation>(player);
                tasy::vec3_f32 forward = tasy::forward_world_Z<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 right = tasy::right_world_X<float>(tasy::versor_f32::from(ori.ori));
                tasy::vec3_f32 up = tasy::up_world_Y<float>(tasy::versor_f32::from(ori.ori));


                if (engine.get_key(tasy::input::Key::W)) {
                    engine.add_force(player, forward * force_mag, tasy::force_mode::FORCE);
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
                    engine.add_torque(player, up * force_mag/2.0f, tasy::force_mode::FORCE);

                }
                if (engine.get_key(tasy::input::Right)) {
                    engine.add_torque(player, -up * force_mag/2.0f, tasy::force_mode::FORCE);
                }
                if (engine.get_key_down(tasy::input::E)) {
                    engine.remove_all_physics_components_from_entity(player);
                }
                if (engine.get_key_down(tasy::input::G)) {
                    engine.set_gravity_active_for_dynamic(player, false);
                }

                if (engine.get_key_down(tasy::input::J)) {
                    engine.destroy_physical_world();
                }
                if (engine.get_key_down(tasy::input::K)) {
                    engine.create_physical_world();
                }
                if (engine.get_key_down(tasy::input::L)) {
                    init();
                }
                if (engine.get_key_down(tasy::input::C)) {
                    engine.remove_all_physics_components_from_entity(player);
                    engine.add_component<tasy::collider_box>(player, tasy::make_collider_box_default());
                }
                if (engine.get_key_down(tasy::input::V)) {
                    auto& col = engine.find_component<tasy::collider_box>(player);
                    col.half_extends /= 2.0f;
                }
                if (engine.get_key_down(tasy::input::B)) {
                    auto& col = engine.find_component<tasy::collider_box>(player);
                    col.half_extends *= 2.0f;
                }
                
            
            }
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
                    vel.angular_world.y() = rot_speed_kin/5.0f;
                }
                if (engine.get_key(tasy::input::Right)) {
                    vel.angular_world.y() = -rot_speed_kin/5.0f;
                }
            }
        }

    }
}