#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_aabb.hpp>
#include <climits>

#include "tasy_lua_user.hpp"
#include <frontend/tasy_physics_api.hpp>

#include <hamilton/tasy_spatial.hpp>


//Componentes que incluimos a Lua:
#include <backend/components/tasy_node.hpp>
#include <tasy_speaker.hpp>
// #include "tasy_lua_binder.hpp"
#include <filesystem>

namespace tasy{

engine* engine::_singleton = nullptr;

    engine& engine::get_engine() {
        assert(_singleton);
        return *_singleton;
    }

    TASY_ENGINE_INIT_ERROR engine::init() {
        assert(!_singleton);
        _singleton = new engine();
        tasy::TASY_ENGINE_INIT_ERROR diagnosis = _singleton->initPriv();
        if (diagnosis != tasy::TASY_ENGINE_INIT_ERROR::NONE) {
            release();
        }
        return diagnosis;
    }

    bool engine::release() {
        assert(_singleton);
        auto b = _singleton->cleanup();
        delete _singleton;
        return b;
    }

    TASY_ENGINE_INIT_ERROR engine::initPriv() {
        //Initialize all the modules and systems
        register_engine_types(engine_lua);
        register_engine_descriptors(*this, engine_lua);
        register_engine_components(*this, engine_ecs_system, engine_lua);

        if (!engine_rendering_system.init(engine_ecs_system))
            return FAILURE_TASY_RENDERING;

        if (!engine_audio.init()) 
            return FAILURE_TASY_AUDIO;

        if (!engine_input.init(engine_rendering_system.get_window()))
            return FAILURE_TASY_INPUT;

        // Physics
        // NOT after init game
        if (!engine_physics_engine.init(time_between_fixed_updates))
            return FAILURE_TASY_PHYSICS_ENGINE;
        
        if (!engine_physics_system.init(&engine_physics_engine))
            return FAILURE_TASY_PHYSICS_SYSTEM;

        if (!engine_physics_engine.create_scene())
            return FAILURE_CREATE_SCENE;


        // LUA
        if (!engine_lua.init()) 
            return FAILURE_TASY_LUA;

        //LOAD GAME
        // FIXME: define these (this conditional logic) in helper module
        game_plugin = LoadLibraryA(
#ifdef NDEBUG
            "game_plugin.dll"
#else
            "game_plugin_d.dll"
#endif
        );

        if(game_plugin==NULL)
            return FAILURE_LOAD_GAMEPLUGIN;

        init_game = (game_function*)GetProcAddress(game_plugin, "init_game");
        update_game = (game_function*)GetProcAddress(game_plugin, "update_game");
        end_game = (game_function*)GetProcAddress(game_plugin, "end_game");
        fixed_update_game = (game_function*)GetProcAddress(game_plugin, "fixed_update_game");
        
        if (!init_game)
            return FAILURE_SEARCH_INIT_GAME;
        if (!update_game)
            return FAILURE_SEARCH_UPDATE_GAME;
        if (!end_game)
            return FAILURE_SEARCH_END_GAME;
        if (!fixed_update_game) {
            return FAILURE_SEARCH_FIXED_UPDATE_GAME;
        }

        if (!init_game(this))
            return FAILURE_LOAD_INIT_GAME;


        last_frame_time_stamp = std::chrono::steady_clock::now();
        return NONE;
    }

    bool engine::update()
    {
        //ENGINE--------------------------
        auto this_frame_timestamp = std::chrono::steady_clock::now();
        auto frame_dt = std::chrono::duration<double>(this_frame_timestamp - last_frame_time_stamp).count();
        last_frame_time_stamp = this_frame_timestamp;

        // Clamp dt
        if (frame_dt > 0.25)
            frame_dt = 0.25;

        dt = frame_dt;
        t += dt;
        time_since_last_fixed_update += dt;

        //INPUT
        engine_input.update();
        update_all_buttons();

        //GAME
        if(update_game) 
            update_game(this);

		engine_audio.update(engine_ecs_system);

		while (time_since_last_fixed_update >= time_between_fixed_updates) {
            fixed_update();
            time_since_last_fixed_update -= time_between_fixed_updates;
        }

        engine_rendering_system.update(engine_ecs_system, get_dt());

        //If either ogre or the game demands the close, or the number of scenes on the stack is zero end the game
        return game_should_continue && 
            !engine_rendering_system.demands_close() && 
            !engine_input.demands_close();
    }

    void engine::fixed_update()
    {
        if (physics_enabled) {
            engine_physics_system.fixed_update(engine_ecs_system, physical_world);
#ifdef _DEBUG
            engine_rendering_system.render_gizmos(physical_world.debug_data_buffer);
#endif
        if (fixed_update_game)
            fixed_update_game(this);
        }
    }

    std::pair<int,int> engine::get_screen_size() {
        return engine_rendering_system.get_window_size();
    }

    TASY_API void engine::set_target_fixed_fps(int fps)
    {
        time_between_fixed_updates = 1000.0/fps;
    }

    TASY_API float engine::get_current_delta_time() const
    {
        return static_cast<float>(dt);
    }

    TASY_API float engine::get_fixed_delta_time() const
    {
        return static_cast<float>(time_between_fixed_updates);
    }

    bool engine::cleanup(){
        //GAME
        if(end_game) end_game(this);
        
        // XXX: read <./tasy_lua_user.hpp:14>!
        engine_lua.destroy();
        //ENGINE
        if (game_plugin != nullptr) {
            const BOOL freed = FreeLibrary(game_plugin);
            if (!freed) {
                //return debugbreak_fail_message("Failed to free game_plugin.dll\n");
                std::cerr << "Failed to free game_plugin.dll\n";
                return false;
            }
        }

        engine_physics_engine.cleanup();
		engine_input.cleanup();
        engine_rendering_system.cleanup(engine_ecs_system);
        engine_audio.close();

        engine_ecs_system.destroy_raw();
        return true;
    }

    TASY_API void engine::set_as_main_camera(tasy::entity ent)
    {
        engine_rendering_system.set_as_main_camera(engine_ecs_system, ent);
    }

    void engine::demand_exit() {
        game_should_continue = false;
    }

    TASY_API tasy::vec3_f32 engine::get_AABB_size(tasy::entity ent)
    {
		tasy::debugbreak_fail_if(!has_component<tasy::rendering_entity>(ent), "This entity does not have a rendering entity component, thus it has no bounding box");
        return engine_rendering_system.backend.get_bounding_box_size(engine_ecs_system.find<tasy::rendering_entity>(ent).rendering_entity_id);
    }
    

#pragma region Entities

    TASY_API tasy::entity engine::create_entity()
    {
        return engine_ecs_system.create_entity();
    }

    TASY_API entity_valid_result engine::is_entity_valid(const tasy::entity entity) const {
        return engine_ecs_system.is_entity_valid(entity);
    }

    TASY_API void engine::remove_collider_from_entity(const tasy::entity entity)
    {
        physics_api::remove_collider_from_entity(engine_ecs_system, entity);
        engine_physics_engine.detach_shape(entity, false);
    }

    TASY_API void engine::remove_sensor_from_entity(const tasy::entity entity)
    {
        physics_api::remove_sensor_from_entity(engine_ecs_system, entity);
        engine_physics_engine.detach_shape(entity, true);
    }

    TASY_API void engine::remove_all_physics_components_from_entity(const tasy::entity entity)
    {
        physics_api::destroy_physical_entity(engine_ecs_system, entity, engine_physics_engine);
    }

    TASY_API void engine::remove_all_3D_rendering_components_from_entity(const tasy::entity ent)
    {
        engine_rendering_system.erase_all_3D_components_from_entity(engine_ecs_system, ent);
    }

    TASY_API void engine::remove_all_2D_rendering_components_from_entity(const tasy::entity ent)
    {
        engine_rendering_system.erase_all_2D_components_from_entity(engine_ecs_system, ent);
    }
    TASY_API void engine::remove_all_rendering_components_from_entity(const tasy::entity ent) {
        remove_all_3D_rendering_components_from_entity(ent);
        remove_all_2D_rendering_components_from_entity(ent);
    }

    void engine::erase_entity(const tasy::entity entity_id) {
        //erase_components_with_extra_steps_needed(entity_id);

        if (engine_physics_engine.entity_has_actor(entity_id)) {
            remove_all_physics_components_from_entity(entity_id);
        }
        remove_all_rendering_components_from_entity(entity_id);

        engine_ecs_system.erase_entity(entity_id);
    }
    bool engine::erase_components_with_extra_steps_needed(const tasy::entity ent_id) {
        (void)ent_id;
        //PHYSICS COMPONENTS======================================================================================================================================================
        // if (engine_ecs_system.has_component<tasy::velocity>(ent_id)) {
        //     erase_component<tasy::velocity>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::acceleration>(ent_id)) {
        //     erase_component<tasy::acceleration>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::rigidbody_static>(ent_id)) {
        //     erase_component<tasy::rigidbody_static>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::rigidbody_dynamic>(ent_id)) {
        //     erase_component<tasy::rigidbody_dynamic>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::rigidbody_kinematic>(ent_id)) {
        //     erase_component<tasy::rigidbody_kinematic>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::collider_box>(ent_id)) {
        //     erase_component<tasy::collider_box>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::collider_sphere>(ent_id)) {
        //     erase_component<tasy::collider_sphere>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::collider_capsule>(ent_id)) {
        //     erase_component<tasy::collider_capsule>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::sensor_box>(ent_id)) {
        //     erase_component<tasy::sensor_box>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::sensor_sphere>(ent_id)) {
        //     erase_component<tasy::sensor_sphere>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::sensor_capsule>(ent_id)) {
        //     erase_component<tasy::sensor_capsule>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::physics_material>(ent_id)) {
        //     erase_component<tasy::physics_material>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::collision>(ent_id)) {
        //     erase_component<tasy::collision>(ent_id);
        // }

        // //RENDERING COMPONENTS===================================================================================================================================================
        // if (engine_ecs_system.has_component<tasy::camera>(ent_id)) {
        //     erase_component<tasy::camera>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::light>(ent_id)) {
        //     erase_component<tasy::light>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::rendering_entity>(ent_id)) {
        //     erase_component<tasy::rendering_entity>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::world_image>(ent_id)) {
        //     erase_component<tasy::world_image>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::particle_generator>(ent_id)) {
        //    erase_component<tasy::particle_generator>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::image2d>(ent_id)) {
        //     erase_component<tasy::image2d>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::node>(ent_id)) {
        //     erase_component<tasy::node>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::uitext>(ent_id)) {
        //     erase_component<tasy::uitext>(ent_id);
        // }

        // //AUDIO COMPONENTS=======================================================================================================================================================
        // if (engine_ecs_system.has_component<tasy::speaker>(ent_id)) {
        //     erase_component<tasy::speaker>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::speaker_core>(ent_id)) {
        //     erase_component<tasy::speaker_core>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::speaker_spatial>(ent_id)) {
        //     erase_component<tasy::speaker_spatial>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::speaker_core>(ent_id)) {
        //     erase_component<tasy::speaker_core>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::speaker_spatial>(ent_id)) {
        //     erase_component<tasy::speaker_spatial>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::bank>(ent_id)) {
        //     erase_component<tasy::bank>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::event>(ent_id)) {
        //     erase_component<tasy::event>(ent_id);
        // }
        // if (engine_ecs_system.has_component<tasy::listener>(ent_id)) {
        //     erase_component<tasy::listener>(ent_id);
        // }
        tasy::unimplemented_fail(
            "unimplemented: refactoring ecs"
        );
    }

    TASY_API void engine::set_rendering_entity_visibility(const tasy::entity ent, const bool visible) {
        tasy::node& node = find_component<tasy::node>(ent);
        node.visible = visible;
    }
    TASY_API bool engine::get_rendering_entity_is_visible(const tasy::entity ent) {
        tasy::node& node = find_component<tasy::node>(ent);
        return node.visible;
    }
    TASY_API void engine::toggle_rendering_entity_visibility(const tasy::entity ent) {
        tasy::node& node = find_component<tasy::node>(ent);
        node.visible = !node.visible;
    }

    TASY_API void engine::look_towards_point(tasy::entity ent, vec3_f32 point, vec3_f32 upwards)
    {
        //FAILS IF ENTITY DOES NOT HAVE ORIENTATION OR POSITION
        tasy::debugbreak_fail_if(!has_component<tasy::orientation>(ent) || !has_component<tasy::position>(ent), "This entity does not posess either orientation or position");
        auto& pos = find_component<tasy::position>(ent);
        auto& orient = find_component<tasy::orientation>(ent);
        vec3_f32 direction_vec = point - pos.pos;
        const auto versor_pointing_dir = tasy::versor_look_z_up_lh(
            // XXX: Ogre's local coordinate systems are right-handed, thus resulting in a backwards forward vector for objects.
            // Therefore, the local direction of an object's 'forward' direction is the negative z direction.
            // So we pass the vector which we want to be our forward looking direction to this function. For that we negate the direction.
            // XXX: update 13/04/2026, we created right-handed and left-handed versions of the look functions,
            // so now we can pass the direction vector directly to the right-handed version of the function, which is more intuitive. 
            -direction_vec,
            upwards
        );
        //auto quat_expected = engine_rendering_system.backend.node_look_at(point, find_component<tasy::node>(ent).node_id);
        orient.ori = versor_pointing_dir.into();//quat_expected;
        //std::cout << "expected: " << quat_expected.i << ' ' << quat_expected.j << ' ' << quat_expected.k << ' ' << quat_expected.r<<" --> "
          //  << versor_pointing_dir.i << ' ' << versor_pointing_dir.j << ' ' << versor_pointing_dir.k << ' ' << versor_pointing_dir.r<<'\n';
    }

    TASY_API void engine::look_towards_entity(tasy::entity ent, tasy::entity entity_look_at, vec3_f32 upwards)
    {
        tasy::debugbreak_fail_if(!has_component<tasy::position>(entity_look_at), "The entity you are trying to look at has no position");
        look_towards_point(ent, find_component<tasy::position>(entity_look_at).pos, upwards);
    }
    void engine::look_towards_direction(tasy::entity ent, vec3_f32 direction, vec3_f32 upwards) {
		look_towards_point(ent, find_component<tasy::position>(ent).pos + direction, upwards);
    }

    void engine::set_orientation_euler_xyz_radians(tasy::entity ent, vec3_f32 euler_radians)
    {
        tasy::debugbreak_fail_if(!has_component<tasy::orientation>(ent), "This entity has no orientation component");

        auto& orient = find_component<tasy::orientation>(ent);

        const auto qx = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 1.0f, 0.0f, 0.0f }, euler_radians.x());
        const auto qy = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 0.0f, 1.0f, 0.0f }, euler_radians.y());
        const auto qz = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 0.0f, 0.0f, 1.0f }, euler_radians.z());

        // Combine in XYZ order and normalize to avoid drift when composing rotations.
        orient.ori = tasy::versor_f32::from(qz * qy * qx).into();
    }

    TASY_API void engine::set_orientation_euler_xyz(tasy::entity ent, vec3_f32 euler_degrees)
    {
        constexpr float k_deg_to_rad = 0.01745329251994329577f;
        set_orientation_euler_xyz_radians(ent, euler_degrees * k_deg_to_rad);
    }

    TASY_API void engine::rotate_orientation_euler_xyz(tasy::entity ent, vec3_f32 euler_degrees)
    {
        tasy::debugbreak_fail_if(!has_component<tasy::orientation>(ent), "This entity has no orientation component");

        auto& orient = find_component<tasy::orientation>(ent);

        constexpr float k_deg_to_rad = 0.01745329251994329577f;
        const auto euler_radians = euler_degrees * k_deg_to_rad;

        const auto qx = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 1.0f, 0.0f, 0.0f }, euler_radians.x());
        const auto qy = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 0.0f, 1.0f, 0.0f }, euler_radians.y());
        const auto qz = tasy::quaternion_from_axis_angle(tasy::vec3_f32{ 0.0f, 0.0f, 1.0f }, euler_radians.z());

        auto delta = qz;
        delta *= qy;
        delta *= qx;

        auto current = orient.ori;
        current *= delta;
        orient.ori = tasy::versor_f32::from(current).into();
    }

    TASY_API tasy::vec3_f32 engine::forward(tasy::orientation ori)
    {
        const auto versor = tasy::versor_f32::from(ori.ori);
        const auto forward = tasy::versor_rotate(versor, tasy::vec3_f32{ 0, 0, 1.0 });

        return forward;
    }

    TASY_API tasy::vec3_f32 engine::right(tasy::orientation ori)
    {
        const auto versor = tasy::versor_f32::from(ori.ori);
        const auto right = tasy::versor_rotate(versor, tasy::vec3_f32{ 1.0, 0, 0 });

        return right;
    }

    TASY_API tasy::vec3_f32 engine::forward_projected(tasy::orientation ori)
    {
        constexpr auto up = tasy::vec3_f32{ 0, 1.0, 0 };
        const auto forward_projected = (forward(ori) - forward(ori).dot(up) * up).normalized();

        return forward_projected;
    }

    TASY_API tasy::vec3_f32 engine::right_projected(tasy::orientation ori)
    {
        constexpr auto up = tasy::vec3_f32{ 0, 1.0, 0 };
        const auto right_projected = (right(ori) - right(ori).dot(up) * up).normalized();

        return right_projected;
    }

    TASY_API tasy::panel engine::get_image_panel(tasy::entity ent_id)
    {
        return engine_rendering_system.get_image_panel(engine_ecs_system, ent_id);
    }
    TASY_API tasy::panel engine::add_new_panel(bool initial_state_is_visible) {
        return engine_rendering_system.backend.tasy_ui->add_new_panel(initial_state_is_visible);
    }

    TASY_API void engine::set_panel_visible(const tasy::panel pan, const bool visible)
    {
        return engine_rendering_system.backend.tasy_ui->set_panel_as_visible(pan,visible);
    }
    TASY_API void engine::hide_all_panels() {
        engine_rendering_system.backend.tasy_ui->hide_all_panels();
    }
    TASY_API void engine::show_all_panels() {
        engine_rendering_system.backend.tasy_ui->show_all_panels();
    }

    TASY_API void engine::show_only_one_panel(const tasy::panel pan) {
        engine_rendering_system.backend.tasy_ui->show_only_one_panel(pan);
    }
    TASY_API void engine::erase_panel(tasy::panel pan) {
        engine_rendering_system.backend.tasy_ui->erase_panel(pan);
    }
    TASY_API bool engine::erase_panel_ok(tasy::panel pan) {
        return engine_rendering_system.backend.tasy_ui.erase_panel_ok(pan);
    }

    TASY_API void engine::pause_render_update()
    {
        engine_rendering_system.pause_update();
    }
    TASY_API void engine::resume_render_update() {
        engine_rendering_system.resume_update();
    }

    TASY_API void engine::stop_all_entity_animations(tasy::entity ent_id) {
        debugbreak_fail_if(!has_component<tasy::rendering_entity>(ent_id), "Error: trying to stop all entity animations from an entity with no rendering component. Thats cannot be done");
        engine_rendering_system.backend.stop_all_entity_animations(find_component<tasy::rendering_entity>(ent_id).rendering_entity_id);
    }

    TASY_API void engine::play_animation(tasy::entity ent_id, std::string anim_name)
    {
        tasy::debugbreak_fail_if(!engine_ecs_system.has_component<tasy::rendering_entity>(ent_id), "This entity does not have a rendering entity attached, so it cannot have animations");
        auto f = find_component<tasy::rendering_entity>(ent_id);
        engine_rendering_system.backend.play_animation(f.rendering_entity_id, anim_name);
    }

    TASY_API void engine::stop_animation(tasy::entity ent_id, std::string anim_name)
    {
        tasy::debugbreak_fail_if(!engine_ecs_system.has_component<tasy::rendering_entity>(ent_id), "This entity does not have a rendering entity attached, so it cannot have animations");
        auto f = find_component<tasy::rendering_entity>(ent_id);
        engine_rendering_system.backend.stop_animation(f.rendering_entity_id, anim_name);
    }

    TASY_API std::vector<std::string> engine::get_all_entity_animations(tasy::entity ent_id)
    {
        tasy::debugbreak_fail_if(!engine_ecs_system.has_component<tasy::rendering_entity>(ent_id), "This entity does not have a rendering entity attached, so it cannot have animations");
        auto f = find_component<tasy::rendering_entity>(ent_id);
        return engine_rendering_system.backend.print_all_animations_names_for_entity(f.rendering_entity_id);
    }

    TASY_API std::vector<std::string> engine::get_all_entity_animations_currently_playing(tasy::entity ent_id)
    {
        tasy::debugbreak_fail_if(!engine_ecs_system.has_component<tasy::rendering_entity>(ent_id), "This entity does not have a rendering entity attached, so it cannot have animations");
        auto f = find_component<tasy::rendering_entity>(ent_id);
        return engine_rendering_system.backend.print_all_entity_animations_currently_playing(f.rendering_entity_id);
    }

#pragma endregion

#pragma region Components

    auto engine::add_component_text(const tasy::entity entity, const tasy::panel panel, const tasy::uitext_descriptor &text, const tasy::rect &rect) -> tasy::uitext& {
        return engine_rendering_system.create_component_uitext(engine_ecs_system, entity, panel, text, rect);
    }
    auto engine::add_component_bundle_text(
        const tasy::entity entity, const tasy::panel panel, const tasy::uitext_descriptor &text, tasy::rect &&rect
    ) -> std::pair<tasy::rect&, tasy::uitext&> {
        auto &constructed_rect = emplace_component<tasy::rect>(entity, std::move(rect));
        auto &constructed_text = add_component_text(entity, panel, text, constructed_rect);
        return std::make_pair(std::ref(constructed_rect), std::ref(constructed_text));
    }

    auto engine::add_component_node_visible(const tasy::entity entity) -> tasy::node & {
        return engine_rendering_system.create_component_node_visible(engine_ecs_system, entity);
    }
    auto engine::add_component_node_invisible(const tasy::entity entity) -> tasy::node & {
        return engine_rendering_system.create_component_node_invisible(engine_ecs_system, entity);
    }

    TASY_API auto engine::add_component_camera(const tasy::entity entity, const tasy::camera_descriptor &camera_desc, const tasy::node &node) -> tasy::camera & {
        return engine_rendering_system.create_component_camera(engine_ecs_system, entity, camera_desc, node);
    }
    TASY_API auto engine::add_component_bundle_camera(const tasy::entity entity, const tasy::camera_descriptor &camera_desc) -> std::pair<tasy::camera &, tasy::node &> {
        auto &constructed_node = add_component_node_visible(entity);
        auto &constructed_camera = add_component_camera(entity, camera_desc, constructed_node);
        return std::make_pair(std::ref(constructed_camera), std::ref(constructed_node));
    }

    TASY_API auto engine::add_component_light(const tasy::entity entity, const tasy::light_descriptor &light_desc, const tasy::node &node) -> tasy::light & {
        return engine_rendering_system.create_component_light(engine_ecs_system, entity, light_desc, node);
    }
    TASY_API auto engine::add_component_bundle_light(const tasy::entity entity, const tasy::light_descriptor &light_desc) -> std::pair<tasy::light &, tasy::node &> {
        auto &constructed_node = add_component_node_visible(entity);
        auto &constructed_light = add_component_light(entity, light_desc, constructed_node);
        return std::make_pair(std::ref(constructed_light), std::ref(constructed_node));
    }

    TASY_API auto engine::add_component_rendering_entity(
        const tasy::entity entity, const tasy::rendering_entity_descriptor &desc, const tasy::node &node
    ) -> tasy::rendering_entity & {
        return engine_rendering_system.create_component_rendering_entity(engine_ecs_system, entity, desc, node);
    }
    TASY_API auto engine::add_component_bundle_rendering_entity(
        const tasy::entity entity, const tasy::rendering_entity_descriptor &desc
    )-> std::pair<tasy::rendering_entity &, tasy::node &> {
        auto &constructed_node = add_component_node_visible(entity);
        auto &constructed_rendering_entity = add_component_rendering_entity(entity, desc, constructed_node);
        return std::make_pair(std::ref(constructed_rendering_entity), std::ref(constructed_node));
    }
    TASY_API auto engine::add_component_rendering_entity_aabb(
        const tasy::entity entity, const tasy::rendering_entity_descriptor& desc, const tasy::node& node
    ) -> std::pair<tasy::rendering_entity&, tasy::aabb&> {
        auto& rendering_entity = add_component_rendering_entity(entity, desc, node);
        auto& aabb = emplace_component<tasy::aabb>(
            entity,
            engine_rendering_system.bounding_box_size(rendering_entity)
        );
        return std::make_pair(std::ref(rendering_entity), std::ref(aabb));
    }
    TASY_API auto engine::add_component_bundle_rendering_entity_aabb(
        const tasy::entity entity, const tasy::rendering_entity_descriptor &desc
    ) -> std::tuple<tasy::rendering_entity &, tasy::node &, tasy::aabb &> {
        auto [rendering_entity, node] = add_component_bundle_rendering_entity(entity, desc);
        auto &aabb = emplace_component<tasy::aabb>(
            entity,
            engine_rendering_system.bounding_box_size(rendering_entity)
        );
        return std::make_tuple(std::ref(rendering_entity), std::ref(node), std::ref(aabb));
    }

    TASY_API auto engine::add_component_world_image(
        const tasy::entity entity, const tasy::world_image_descriptor &image_desc, const tasy::node &node
    ) -> tasy::world_image & {
        return engine_rendering_system.create_component_world_image(engine_ecs_system, entity, image_desc, node);
    }
    TASY_API auto engine::add_component_bundle_world_image(
        const tasy::entity entity, const tasy::world_image_descriptor &image_desc
    ) -> std::pair<tasy::world_image &, tasy::node &> {
        auto &constructed_node = add_component_node_visible(entity);
        auto &constructed_world_image = add_component_world_image(entity, image_desc, constructed_node);
        return std::make_pair(std::ref(constructed_world_image), std::ref(constructed_node));
    }

    TASY_API auto engine::add_component_image_visible(
        const tasy::entity entity, const tasy::panel &panel, const tasy::image_descriptor &image_desc, const tasy::rect &rect
    ) -> tasy::image2d & {
        return engine_rendering_system.create_component_image_visible(engine_ecs_system, entity, panel, image_desc, rect);
    }
    TASY_API auto engine::add_component_image_invisible(
        const tasy::entity entity, const tasy::panel &panel, const tasy::image_descriptor &image_desc, const tasy::rect &rect
    ) -> tasy::image2d & {
        return engine_rendering_system.create_component_image_invisible(engine_ecs_system, entity, panel, image_desc, rect);
    }
    TASY_API auto engine::add_component_bundle_image_visible(
        const tasy::entity entity, const tasy::panel &panel, const tasy::image_descriptor &image_desc, tasy::rect &&rect
    ) -> std::pair<tasy::image2d &, tasy::rect &> {
        auto &constructed_rect = emplace_component<tasy::rect>(entity, std::move(rect));
        auto &constructed_image = add_component_image_visible(entity, panel, image_desc, constructed_rect);
        return std::make_pair(std::ref(constructed_image), std::ref(constructed_rect));
    }
    TASY_API auto engine::add_component_bundle_image_invisible(
        const tasy::entity entity, const tasy::panel &panel, const tasy::image_descriptor &image_desc, tasy::rect &&rect
    ) -> std::pair<tasy::image2d &, tasy::rect &> {
        auto &constructed_rect = emplace_component<tasy::rect>(entity, std::move(rect));
        auto &constructed_image = add_component_image_invisible(entity, panel, image_desc, constructed_rect);
        return std::make_pair(std::ref(constructed_image), std::ref(constructed_rect));
    }


    TASY_API auto engine::add_component_bundle_button(
        const tasy::entity entity, const tasy::panel &panel, const tasy::button &button, const tasy::image_descriptor &image_desc, tasy::rect &&rect
    ) -> std::pair<tasy::image2d&, tasy::rect &> {
        auto &constructed_rect = emplace_component<tasy::rect>(entity, std::move(rect));
        auto &constructed_image = add_component_image_visible(entity, panel, image_desc, constructed_rect);
        add_component<tasy::button>(entity, button);
        return std::make_pair(std::ref(constructed_image), std::ref(constructed_rect));
    }


    TASY_API auto engine::add_component_particle_generator(
        const tasy::entity entity, const tasy::particle_generator_descriptor &generator_desc, const tasy::node &node) -> tasy::particle_generator &
    {
        return engine_rendering_system.create_component_particle_generator(engine_ecs_system, entity, generator_desc, node);
    }
    TASY_API auto engine::add_component_bundle_particle_generator(
        const tasy::entity entity, const tasy::particle_generator_descriptor &generator_desc
    ) -> std::pair<tasy::particle_generator &, tasy::node &> {
        auto &constructed_node = add_component_node_visible(entity);
        auto &constructed_particle_generator = add_component_particle_generator(entity, generator_desc, constructed_node);
        return std::make_pair(std::ref(constructed_particle_generator), std::ref(constructed_node));
    }


    TASY_API void engine::set_sky_dome(const std::string &png_path, float curvature, float tiling, float distance, bool draw_first)
    {
        engine_rendering_system.backend.set_sky_dome(png_path, curvature, tiling, distance, draw_first);
    }

    TASY_API void engine::set_sky_plane(const std::string& png_path, float scale, float tiling, float distance, float bow, bool draw_first, int x_segments, int y_segments) {
        engine_rendering_system.backend.set_sky_plane(png_path, scale, tiling, distance, bow, draw_first, x_segments, y_segments);
    }

    TASY_API void engine::scale_proportionally_to_width(tasy::entity id, float measure)
    {
		debugbreak_fail_if(!has_component<tasy::scale>(id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure /size.x();
    }

    TASY_API void engine::scale_proportionally_to_height(tasy::entity id, float measure)
    {
        debugbreak_fail_if(!has_component<tasy::scale>(id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure / size.y();
    }

    TASY_API void engine::scale_proportionally_to_depth(tasy::entity id, float measure)
    {
        debugbreak_fail_if(!has_component<tasy::scale>(id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure / size.z();
    }
#pragma endregion

#pragma region Audio

    bool engine::play_sound(tasy::entity entID)
    {
        bool sound_played = engine_audio.play_sound(engine_ecs_system, entID);
        return sound_played;
    }

    TASY_API void engine::play_sound_expect(const tasy::entity entID) {
        bool sound_played = play_sound(entID);
        tasy::debugbreak_fail_unless(sound_played, "Failed to play sound. This can be caused by multiple reasons, such as the entity not having a speaker component, or the audio file not being found. Check previous logs for more details.");
    }

    TASY_API bool engine::play_sound_by_name(const tasy::entity entID, const std::string name)
    {
        bool sound_played = engine_audio.play_sound_by_name(engine_ecs_system, entID, name);
        return sound_played;
    }

    TASY_API bool engine::stop_sound(const tasy::entity entID)
    {
        bool sound_stopped = engine_audio.stop_channel(engine_ecs_system, entID);
        return sound_stopped;
    }

    TASY_API void engine::stop_sound_expect(const tasy::entity entID)
    {
        bool sound_played = play_sound(entID);
        tasy::debugbreak_fail_unless(sound_played, "Failed to play sound. This can be caused by multiple reasons, such as the entity not having a speaker component, or the audio file not being found. Check previous logs for more details.");
    }

    TASY_API void engine::play_event(tasy::entity entID)
    {
        auto& evt = engine_ecs_system.find<tasy::event>(entID);
        engine_audio.load_event(evt);
        engine_audio.play_event(audio::event_handle{ evt.instance });
    }

    TASY_API void engine::play_event_by_name(tasy::entity entID, const std::string name)
    {
        engine_audio.load_event_by_name(entID, name);
        engine_audio.play_event_by_name(entID, name);
    }

    TASY_API bool engine::set_event_parameter(tasy::entity entID, const std::string& parameter_name, float f_value) {

        auto& evt = engine_ecs_system.find<tasy::event>(entID);
        bool parameter_changed = engine_audio.set_event_parameter(audio::event_handle{ evt.instance }, parameter_name, f_value);
        return parameter_changed;
    }

    TASY_API void engine::set_event_parameter_expect(tasy::entity entID, const std::string &parameter_name, float f_value) {
        const bool parameter_changed = set_event_parameter(entID, parameter_name, f_value);
        tasy::debugbreak_fail_unless(parameter_changed, "Failed to set event parameter. This can be caused by multiple reasons, such as the entity not having an event component, the event not being loaded, or the parameter name being incorrect. Check previous logs for more details.");
    }

    TASY_API bool engine::get_event_parameter(tasy::entity entID, const std::string& parameter_name, float &f_value) {

        auto& evt = engine_ecs_system.find<tasy::event>(entID);
        bool parameter_changed = engine_audio.get_event_parameter(audio::event_handle{ evt.instance }, parameter_name, f_value);
        return parameter_changed;
    }
    TASY_API float engine::get_event_parameter_expect(tasy::entity entID, const std::string& parameter_name) {
        float f_value;
        const bool parameter_changed = get_event_parameter(entID, parameter_name, f_value);
        tasy::debugbreak_fail_unless(parameter_changed, "Failed to get event parameter. This can be caused by multiple reasons, such as the entity not having an event component, the event not being loaded, or the parameter name being incorrect. Check previous logs for more details.");
        return f_value;
    }

    TASY_API void engine::stop_event(tasy::entity entID)
    {
        auto& evt = engine_ecs_system.find<tasy::event>(entID);
        engine_audio.stop_event(audio::event_handle{ evt.instance });
        evt.instance = nullptr;
    }

    TASY_API void engine::audio_update()
    {
        engine_audio.update(engine_ecs_system);
    }

#pragma endregion

#pragma region Input
    bool engine::get_key(tasy::input::Key key)
    {
        return engine_input.get_key(key);
    }

    bool engine::get_key_down(tasy::input::Key key)
    {
        return engine_input.get_key_down(key);
    }

    bool engine::get_key_up(tasy::input::Key key)
    {
        return engine_input.get_key_up(key);
    }

    bool engine::get_mouse(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse(button);
    }

    bool engine::get_mouse_down(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse_down(button);
    }

    bool engine::get_mouse_up(tasy::input::mouse_button button)
    {
        return engine_input.get_mouse_up(button);
    }

    input::screen_position engine::get_mouse_position(void)
    {
        input::screen_position temp = engine_input.get_mouse_position();
        return temp;
    }

    input::screen_position engine::get_mouse_delta(void)
    {
        input::screen_position temp = engine_input.get_mouse_delta();
        return temp;
    }

    void engine::set_mouse_position(input::screen_position pos)
    {
        engine_input.set_mouse_position(pos);
    }

    TASY_API void engine::toggle_show_cursor(bool show)
    {
        engine_input.toggle_show_cursor(show);
    }

    void engine::update_all_buttons()
    {
        std::pair<int, int> screen_size = get_screen_size();
        auto buttons_view = engine_ecs_system.iter_leading<tasy::button&, const tasy::image2d&, const tasy::rect&>();
        for (auto [entity_id, button, image, rect] : buttons_view) {
            if (!image.visible || !engine_rendering_system.backend.tasy_ui->is_panel_visible(get_image_panel(entity_id))) continue;
            // FIXME: choose
            if (rect.center)
                engine_input.update_button_centered(button, rect, screen_size.first, screen_size.second);
            else
                engine_input.update_button_corner(button, rect, screen_size.first, screen_size.second);
        }
    }

    /*TASY_API void engine::update_button(tasy::entity ent, int screen_w, int screen_h)
    {
        auto& btn = find_component<tasy::button>(ent);

        auto& rect = find_component<tasy::rect>(ent);

        engine_input.update_button(btn, rect, screen_w, screen_h);
    }*/

#pragma endregion

#pragma region physics

    void engine::create_physical_world() {
        physics_api::create_world(engine_physics_engine);
    }
    void engine::destroy_physical_world() {
        physics_api::destroy_world(engine_physics_engine);
    }
    void engine::add_force(tasy::entity entity, vec3_f32 force, force_mode mode) {
        physics_api::add_force(entity, physical_world, force, mode);
    }
    void engine::add_torque(tasy::entity entity, vec3_f32 torque, force_mode mode) {
        physics_api::add_torque(entity, physical_world, torque, mode);
    }
    void engine::update_physics() {
        physics_api::update_now(engine_ecs_system, physical_world, engine_physics_system);
    }
    std::pair<tasy::vec3_f32, tasy::quaternion_f32> engine::get_next_transform(tasy::entity entity, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp) {
        return physics_api::get_next_kinematic_transform(engine_physics_system, entity, time_between_fixed_updates, pos_cmp, vel_cmp, ori_cmp, acc_cmp, rb_kin_cmp);
    }
    void engine::set_physics_enable(bool enable) {
        physics_enabled = enable;
    }
    void engine::set_gravity_active_for_dynamic(entity ent, bool active) {
        physics_api::set_gravity_active(ent, active, engine_physics_engine);
    }
    void engine::set_entity_active_physics(tasy::entity entity, bool active) {
        if (active) physics_api::mark_to_add_physical_entity_to_world(entity, physical_world);
        else physics_api::mark_to_remove_physical_entity_from_world(entity, physical_world);
    }
    void engine::lock_rb_dynamic_axis(tasy::entity entity, bool state, tasy::Axis_Lock axis_lock) {
        physics_api::lock_axis(entity, state, axis_lock, engine_physics_engine);
    }
    bool engine::check_raycast(const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance) {
        return physics_api::check_raycast(engine_physics_engine, origin, dir, distance, hitEntity, hitDistance);
    }
    bool engine::check_sphere_overlap(const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities) {
        return physics_api::check_sphere_overlap(engine_physics_engine, center, radius, hitEntities);
    }
    bool engine::check_box_overlap(const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities) {
        return physics_api::check_box_overlap(engine_physics_engine, center, halfSide, hitEntities);
    }
    bool engine::check_capsule_overlap(const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities) {
        return physics_api::check_capsule_overlap(engine_physics_engine, center, radius, halfHeight, hitEntities);
    }


    void engine::set_screen_size(vec2<int> window_size) {
		engine_rendering_system.backend.set_screen_size(window_size);
    }

#pragma endregion

#pragma region Lua
    TASY_API void engine::load_level_n_unload_prior(const std::string& level) {
        unload_level_ok();
        load_level(level);
    }
    void engine::load_level(const std::string& level)
    {
        engine_lua.load_level(this, level);
    }

    TASY_API bool engine::load_level_ok(const std::string &level) {
        if (std::filesystem::exists(level)) {
            load_level(level);
            return true;
        } else {
            return false;
        }
    }

    void engine::unload_level()
    {
        engine_lua.unload_level(this);
    }
    bool engine::unload_level_ok() {
        return engine_lua.unload_level_ok(this);
    }
    TASY_API void engine::unload_all_levels() {
        engine_lua.unload_all_levels(this);
    }

    tasy::entity engine::instantiate(const std::string& path)
    {
        return engine_lua.instantiate(this, path);
    }

    TASY_API bool engine::instantiate_ok(const std::string &path, tasy::entity &ent) {
        if (std::filesystem::exists(path)) {
            ent = instantiate(path);
            return true;
        } else {
            return false;
        }
    }

#pragma endregion


    
}