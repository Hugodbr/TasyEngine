#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <climits>

#include <tasy_lua_binder.hpp>
#include <frontend/tasy_physics_api.hpp>

#include <hamilton/tasy_spatial.hpp>


//Componentes que incluimos a Lua:
#include <backend/components/tasy_node.hpp>
#include <tasy_speaker.hpp>
namespace tasy{

    void engine::init() {

        //Initialize all the modules and systems
        engine_ecs_system.init();
        engine_rendering_system.init(engine_ecs_system);

        //// TODO: Inicializamos el OverlaySystem (esto es lo que estaba en ogre_main_loop)
        //auto overlay_system = std::make_unique<Ogre::OverlaySystem>();
        //scene_manager->addRenderQueueListener(overlay_system.get());

        engine_audio.init();
        engine_input.init(engine_rendering_system.get_window());

        // Physics
        engine_physics_engine.init(time_between_fixed_updates);
        engine_physics_system.init(&engine_physics_engine);

        // - PHYSX TEST. DO NOT ERASE
        engine_physics_engine.create_scene();
        //engine_physics_engine.create_rigid_dynamic(1);
        //engine_physics_engine.attach_collider(1, box_geometry(10.0f, 10.0f, 10.0f));
        //engine_physics_engine.set_position(1, { 0.0f, 40.0f, 0.0f });
        //engine_physics_engine.add_entity_actor_to_scene(1);
        ////engine_physics_engine.add_force(1, { 0.0f, 30.0f, 0.0f }, force_mode::IMPULSE);
        ////std::cout << "init y: " << engine_physics_engine.get_position(1).y() << std::endl;
        //engine_physics_engine.create_rigid_static(2);
        //engine_physics_engine.attach_collider(2, box_geometry(100.0f, 5.0f, 100.0f));
        //engine_physics_engine.set_position(2, { 0.0f, 0.0f, 0.0f });
        //engine_physics_engine.add_entity_actor_to_scene(2);
        // - END PHYSX TEST. DO NOT ERASE


        // LUA
        lua_component_registry = new tasy::ComponentRegistry();
        tasy::LuaBinder::init_lua(lua_state);

        initialize_engine_component_lua();

        //LOAD GAME
        // FIXME: define these (this conditional logic) in helper module
        game_plugin = LoadLibraryA(
#ifdef NDEBUG
            "game_plugin.dll"
#else
            "game_plugin_d.dll"
#endif
        );
        if(game_plugin==NULL){
            //TODO: ensure game plugin is loaded
            debugbreak_fail_message("A game plugin could not be loaded");
        }else{
            init_game = (game_function*)GetProcAddress(game_plugin, "init_game");
            update_game = (game_function*)GetProcAddress(game_plugin, "update_game");
            end_game = (game_function*)GetProcAddress(game_plugin, "end_game");
            fixed_update_game = (game_function*)GetProcAddress(game_plugin, "fixed_update_game");
        }
        if(init_game) 
        {   
            init_game(this);
        }

        last_frame_time_stamp = std::chrono::steady_clock::now();
    }

    bool engine::update(){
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

		engine_audio.update();

		while (time_since_last_fixed_update >= time_between_fixed_updates) {
            fixed_update();
            time_since_last_fixed_update -= time_between_fixed_updates;
        }

        engine_rendering_system.update(engine_ecs_system);

        //If either ogre or the game demands the close, or the number of scenes on the stack is zero end the game
        return game_should_continue && 
            !engine_rendering_system.demands_close() && 
            !engine_input.demands_close();
    }

    void engine::fixed_update()
    {
        if (fixed_update_game) 
            fixed_update_game(this);

        engine_physics_system.fixed_update(engine_ecs_system, physical_world);
#ifdef _DEBUG
        engine_rendering_system.render_gizmos(physical_world.debug_data_buffer);
#endif
        // - PHYSX TEST. DO NOT ERASE
        //std::cout << "update y: " << engine_physics_engine.get_position(1).y() << " \n";
    }

    std::pair<int,int> engine::get_screen_size() {
        return engine_rendering_system.get_window_size();
    }

    void engine::set_target_fps(int fps)
    {
        time_between_fixed_updates = 1000/fps;
    }

    void engine::cleanup(){
        //GAME
        if(end_game) end_game(this);
        
        //ENGINE
        const BOOL freed = FreeLibrary(game_plugin);
        if(!freed){
            //TODO: ensure game plugin is unloaded
            debugbreak_fail_message("Failed to free game_plugin.dll\n");
        }

        engine_physics_engine.cleanup();
		engine_input.cleanup();
        engine_rendering_system.cleanup(engine_ecs_system);
        engine_audio.close();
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
		tasy::debugbreak_fail_if(!has_component(ecs::RENDERING_ENTITY_CMP_ID, ent), "This entity does not have a rendering entity component, thus it has no bounding box");
        return engine_rendering_system.backend.get_bounding_box_size(engine_ecs_system.find<tasy::rendering_entity>(ecs::RENDERING_ENTITY_CMP_ID, ent).rendering_entity_id);
    }
    

#pragma region Entities

    TASY_API tasy::entity engine::create_entity()
    {
        return engine_ecs_system.create_entity();
    }

    TASY_API tasy::entity engine::create_entity_with_transform()
    {
        tasy::entity new_entity = engine_ecs_system.create_entity();
        /**
         * @note @ChichoRD quisiera que estas tres variables globales existieran ya de por si cada una en su unidad de tradducción
         * accesibles desde todo el que enlace.
         * Con la propuesta de @ChichoRD estas tres y todos los demas cmp_ids existirian siempre cuando se necesiten
         * SIN NECESIDAD DE HACER OVERLOADS MAGICOS QUE DETECTEN QUE COMPONENTE HAS METIDO
         * y quedaria el codigo de añadir todo igual como en el comentario de abajo.
         * @Eric11195 mi mas sincero pesame por hacer 50 overlods a mano
         */
         // static const auto position_cmp_id = get_engine_cmp_id(tasy::ecs::POSITION_CMP_ID);
         // static const auto orientation_cmp_id = get_engine_cmp_id(tasy::ecs::ORIENTATION_CMP_ID);
         // static const auto scale_cmp_id = get_engine_cmp_id(tasy::ecs::SCALE_CMP_ID);

         /**
          * @note @ChichoRD: Se tiene que hacer en dos pasos,
          * pegarse con el infierno de `Overload Resolution` de c++ para tener que
          * escribir una línea menos de código como usuario no merece la pena
          * @example
          * ```c++
          * // step 1.
          * const auto complex_component = engine.create_complex_component(args...);
          * // step 2.
          * engine.add_component(cmp_id, ent_id, complex_component);
          * ```
          */
        add_component<tasy::position>(new_entity);
        add_component<tasy::orientation>(new_entity);
        add_component<tasy::scale>(new_entity);
        return new_entity;
    }

    void engine::erase_entity(tasy::entity entity_id) {
		//erase_all_entity_components(entity_id);
        engine_ecs_system.erase_entity(entity_id);
    }

    TASY_API void engine::set_rendering_entity_visibility(const tasy::entity ent, const bool visible) {
        tasy::node& node = find_component<tasy::node>(ecs::NODE_CMP_ID, ent);
        node.visible = visible;
    }
    TASY_API bool engine::get_rendering_entity_is_visible(const tasy::entity ent) {
        tasy::node& node = find_component<tasy::node>(ecs::NODE_CMP_ID, ent);
        return node.visible;
    }
    TASY_API void engine::toggle_rendering_entity_visibility(const tasy::entity ent) {
        tasy::node& node = find_component<tasy::node>(ecs::NODE_CMP_ID, ent);
        node.visible = !node.visible;
    }

    TASY_API void engine::look_towards_point(tasy::entity ent, vec3_f32 point, vec3_f32 upwards)
    {
        //FAILS IF ENTITY DOES NOT HAVE ORIENTATION OR POSITION
        tasy::debugbreak_fail_if(!has_component(ecs::ORIENTATION_CMP_ID, ent) || !has_component(ecs::POSITION_CMP_ID, ent), "This entity does not posess either orientation or position");
        auto& pos = find_component<tasy::position>(ecs::POSITION_CMP_ID, ent);
        auto& orient = find_component<tasy::orientation>(ecs::ORIENTATION_CMP_ID, ent);
        vec3_f32 direction_vec = point - pos.pos;
        const auto versor_pointing_dir = tasy::versor_look_z_up(
            // XXX: Ogre's local coordinate systems are right-handed, thus resulting in a backwards forward vector for objects.
            // Therefore, the local direction of an object's 'forward' direction is the negative z direction.
            // So we pass the vector which we want to be our forward looking direction to this function. For that we negate the direction. 
            -direction_vec,
            upwards
        );
        //auto quat_expected = engine_rendering_system.backend.node_look_at(point, find_component<tasy::node>(ecs::NODE_CMP_ID,ent).node_id);
        orient.ori = versor_pointing_dir.into();//quat_expected;
        //std::cout << "expected: " << quat_expected.i << ' ' << quat_expected.j << ' ' << quat_expected.k << ' ' << quat_expected.r<<" --> "
          //  << versor_pointing_dir.i << ' ' << versor_pointing_dir.j << ' ' << versor_pointing_dir.k << ' ' << versor_pointing_dir.r<<'\n';
    }

    TASY_API void engine::look_towards_entity(tasy::entity ent, tasy::entity entity_look_at, vec3_f32 upwards)
    {
        tasy::debugbreak_fail_if(!has_component(ecs::POSITION_CMP_ID, entity_look_at), "The entity you are trying to look at has no position");
        look_towards_point(ent, find_component<tasy::position>(ecs::POSITION_CMP_ID, entity_look_at).pos, upwards);
    }
    void engine::look_towards_direction(tasy::entity ent, vec3_f32 direction, vec3_f32 upwards) {
		look_towards_point(ent, find_component<tasy::position>(ecs::POSITION_CMP_ID, ent).pos + direction, upwards);
    }

    void engine::set_orientation_euler_xyz_radians(tasy::entity ent, vec3_f32 euler_radians)
    {
        tasy::debugbreak_fail_if(!has_component(ecs::ORIENTATION_CMP_ID, ent), "This entity has no orientation component");

        auto& orient = find_component<tasy::orientation>(ecs::ORIENTATION_CMP_ID, ent);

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
        tasy::debugbreak_fail_if(!has_component(ecs::ORIENTATION_CMP_ID, ent), "This entity has no orientation component");

        auto& orient = find_component<tasy::orientation>(ecs::ORIENTATION_CMP_ID, ent);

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
        return engine_rendering_system.backend.tasy_ui.add_new_panel(initial_state_is_visible);
    }

    TASY_API void engine::set_panel_visible(const tasy::panel pan, const bool visible)
    {
        return engine_rendering_system.backend.tasy_ui.set_panel_as_visible(pan,visible);
    }
    TASY_API void engine::hide_all_panels() {
        engine_rendering_system.backend.tasy_ui.hide_all_panels();
    }
    TASY_API void engine::show_all_panels() {
        engine_rendering_system.backend.tasy_ui.show_all_panels();
    }

    TASY_API void engine::show_only_one_panel(const tasy::panel pan) {
        engine_rendering_system.backend.tasy_ui.show_only_one_panel(pan);
    }
    TASY_API void engine::erase_panel(tasy::panel pan) {
        engine_rendering_system.backend.tasy_ui.erase_panel(pan);
    }

#pragma endregion

#pragma region Components

    tasy::component engine::register_component() {
        return engine_ecs_system.register_component();
    }

    TASY_API bool engine::has_component(tasy::entity ent_id, ecs::cmp_ids cmp_id) const
    {
        return engine_ecs_system.has_component(cmp_id, ent_id);
    }
    TASY_API bool engine::has_component(tasy::component cmp_id, tasy::entity ent_id) const
    {
        return engine_ecs_system.has_component(cmp_id, ent_id);
    }

    void engine::unregister_component(tasy::component cmp_id) {
        engine_ecs_system.unregister_component(cmp_id);
    }

    tasy::component engine::get_cmp_id(ecs::cmp_ids cmp_enum_value) {
        return engine_ecs_system.get_cmp_id(cmp_enum_value);
    }

    TASY_API void engine::set_sky_dome(const std::string& png_path, float curvature, float tiling, float distance, bool draw_first)
    {
        engine_rendering_system.backend.set_sky_dome(png_path, curvature, tiling, distance, draw_first);
    }

    void engine::scale_proportionally_to_width(tasy::entity id, float measure)
    {
		debugbreak_fail_if(!has_component(ecs::SCALE_CMP_ID, id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(ecs::SCALE_CMP_ID, id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure /size.x();
    }

    void engine::scale_proportionally_to_height(tasy::entity id, float measure)
    {
        debugbreak_fail_if(!has_component(ecs::SCALE_CMP_ID, id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(ecs::SCALE_CMP_ID, id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure / size.y();
    }

    void engine::scale_proportionally_to_depth(tasy::entity id, float measure)
    {
        debugbreak_fail_if(!has_component(ecs::SCALE_CMP_ID, id), "This entity has no rendering_entity component");
        auto& scale = find_component<tasy::scale>(ecs::SCALE_CMP_ID, id);
        auto size = get_AABB_size(id);
        scale.scale = scale.scale * measure / size.z();
    }

    void engine::initialize_general_component_lua()
    {

        //______________VEC3______________

        // Vec3 is complicated... the components are functions.
        // teach the vec to Lua (With Factories and Properties for dodge the overloads)
        lua_state.new_usertype<tasy::vec3_f32>("Vec3",

            // 1. FACTORY: teach how to build a Vec3 from Lua
            sol::call_constructor, sol::factories(
                []() { return tasy::vec3_f32{}; },
                [](float x, float y, float z) { return tasy::vec3_f32{ x, y, z }; }
            ),

            // 2. PROPERTIES: We use lambdas to call the correct function x()
            "x", sol::property(
                [](const tasy::vec3_f32& v) -> float { return v.x(); }, // Getter
                [](tasy::vec3_f32& v, float val) { v.x() = val; } // Setter
            ),
            "y", sol::property(
                [](const tasy::vec3_f32& v) -> float { return v.y(); },
                [](tasy::vec3_f32& v, float val) { v.y() = val; }
            ),
            "z", sol::property(
                [](const tasy::vec3_f32& v) -> float { return v.z(); },
                [](tasy::vec3_f32& v, float val) { v.z() = val; }
            )
        );
        //______________Node______________

        lua_state.new_usertype<tasy::node>("Node");

         // Register wirh a Lambda that call the engine
        lua_component_registry->register_component_type<bool>("node",
            [this](tasy::entity ent, bool visible) {
                // this call our function whith the special engine logic
                this->add_component<tasy::node>(ent, visible);
            }
        );

        //______________Position______________

        lua_state.new_usertype<tasy::position>("Position",
            sol::constructors<tasy::position(), tasy::position(tasy::vec3_f32)>(),
            "pos", &tasy::position::pos
        );

        // We regestry wirh a Lambda that call the engine
        lua_component_registry->register_component_type<tasy::position>("position",
            [this](tasy::entity ent, tasy::position data) {
                // this call our function whith the special engine logic
                this->add_component<tasy::position>(ent, data);
            }
        );

        //______________Orientation______________

        // We registry th orientation
        lua_state.new_usertype<tasy::orientation>("Orientation",
            sol::constructors<tasy::orientation(), tasy::orientation(tasy::quaternion_f32)>(),
            "make_orientation_default", sol::factories(make_orientation_default)
        );
        lua_component_registry->register_component_type<tasy::orientation>("orientation",
            [this](tasy::entity ent, tasy::orientation data) {
                this->add_component<tasy::orientation>(ent, data);
            }
        );

        //______________scale______________

        lua_state.new_usertype<tasy::scale>("Scale",
            sol::constructors<tasy::scale(), tasy::scale(tasy::vec3_f32)>(),
            "scale", &tasy::scale::scale
        );

        lua_component_registry->register_component_type<tasy::scale>("scale",
            [this](tasy::entity ent, tasy::scale data) {
                this->add_component<tasy::scale>(ent, data);
            }
        );

        //______________Rendering_Entity______________

        // Register RenderingEntity(Use an struct)
            // Define a temporal struct just to reed the string from lua
        struct LuaRenderingProxy { std::string mesh_name; };

        lua_state.new_usertype<LuaRenderingProxy>("RenderingEntity",
            sol::constructors<LuaRenderingProxy(std::string)>(),
            "mesh_name", &LuaRenderingProxy::mesh_name
        );

        lua_component_registry->register_component_type<LuaRenderingProxy>("rendering_entity",
            [this](tasy::entity ent, LuaRenderingProxy data) {
                // use de lua string to call the ogre function
                this->add_component<tasy::rendering_entity>(ent, data.mesh_name);
            }
        );

        //______________Light______________
        // Register the light (Proxy to the color, distance and type)
        struct Lua_Light_Proxy {
            int type; // 0 -> LT_POINT
            tasy::vec3_f32 color;
            float distance;
        };
        lua_state.new_usertype<Lua_Light_Proxy>("Light",
            sol::constructors<Lua_Light_Proxy(int, tasy::vec3_f32, float)>(),
            "type", &Lua_Light_Proxy::type,
            "color", &Lua_Light_Proxy::color,
            "distance", &Lua_Light_Proxy::distance
        );
        lua_component_registry->register_component_type<Lua_Light_Proxy>("light",
            [this](tasy::entity ent, Lua_Light_Proxy data) {
                // Cast the Lua int to an stric enum of C++
                this->add_component<tasy::light>(ent, (tasy::light::types)data.type, data.color, data.distance);
            }
        );


        //______________Particle_Generator______________

        /*
        // We registry th orientation
        lua_state.new_usertype<tasy::particle_generator>("Particle_generator",
            sol::constructors<tasy::particle_generator()>()
        );
        */

        // We register wirh a Lambda that call the engine
        lua_component_registry->register_component_type<tasy::particle_generator>("particle_generator",
            [this](tasy::entity ent, tasy::particle_generator data) {
                // this call our function whith the special engine logic
                this->add_component<tasy::particle_generator>(ent, data);
            }
        );

        //______________Camera______________

        // Register the camera
        struct LuaCameraProxy {};
        lua_state.new_usertype<LuaCameraProxy>("Camera",
            sol::constructors<LuaCameraProxy()>()
        );
        lua_component_registry->register_component_type<LuaCameraProxy>("camera",
            [this](tasy::entity ent, LuaCameraProxy /*data*/) {
                this->add_component<tasy::camera>(ent);
            }
        );

        //______________World_Image______________

        struct LuaWorldImageProxy { std::string image_name; }; // estaria guay añadirle otras propiedades: bool visible, float opacity

        lua_state.new_usertype<LuaWorldImageProxy>("WorldImage",
            sol::constructors<LuaWorldImageProxy(std::string)>(),
            "image_name", &LuaWorldImageProxy::image_name
        );

        lua_component_registry->register_component_type<LuaWorldImageProxy>("world_image",
            [this](tasy::entity ent, LuaWorldImageProxy data) {
                // Inyectamos el componente visual con el string que nos llega desde Lua
                this->add_component<tasy::world_image>(ent, data.image_name);
            }
        );
    }

    void engine::initialize_audio_component_lua()
    {

        //______________Speaker______________
        lua_state.new_usertype<tasy::speaker>("Speaker",
            sol::constructors<decltype(tasy::make_speaker)>()
        );

        lua_component_registry->register_component_type<tasy::speaker>("speaker",
            [this](tasy::entity ent, tasy::speaker data) {
                this->add_component<tasy::speaker>(ent, data);
            }
        );

        //Speaker_core and Speaker_spatial is add automatically so we don't need to parse

        //______________Bank______________

        //lua_state.new_usertype<tasy::bank>("Bank",
        //    sol::constructors<tasy::bank(const char* name)>()
        //);

        //lua_component_registry->register_component_type<tasy::bank>("bank",
        //    [this](tasy::entity ent, tasy::bank data) {
        //        this->add_component<tasy::bank>(ent, data);
        //    }
        //);

        ////______________Event______________

        //lua_state.new_usertype<tasy::event>("Event",
        //    sol::constructors<tasy::event(const char* name)>()
        //);

        //lua_component_registry->register_component_type<tasy::event>("event",
        //    [this](tasy::entity ent, tasy::event data) {
        //        this->add_component<tasy::event>(ent, data);
        //    }
        //);

        ////______________Listener______________

        //lua_state.new_usertype<tasy::listener>("Listener",
        //    sol::constructors<tasy::listener()>()
        //);

        //lua_component_registry->register_component_type<tasy::listener>("listener",
        //    [this](tasy::entity ent, tasy::listener data) {
        //        this->add_component<tasy::listener>(ent, data);
        //    }
        //);
    }

    void engine::initialize_UI_component_lua()
    {

        ////______________Button______________

        //lua_state.new_usertype<tasy::button>("Button");

        //lua_component_registry->register_component_type<sol::table>("button",
        //    [this](tasy::entity ent, sol::table data)
        //    {
        //        tasy::panel scene_id = data["scene_id"];
        //        std::string default_image = data["default_image"];
        //        std::string hovering_image = data["hovering_image"];
        //        std::string clicked_image = data["clicked_image"];
        //        bool visible = data.get_or("visible", true);

        //        //ExtraParameters
        //        if (data["pos"].valid() && data["size"].valid()) {
        //            tasy::vec2_f32 pos = data["pos"];
        //            tasy::vec2_f32 size = data["size"];
        //            bool center = data.get_or("center", false);

        //            this->add_component<tasy::button>(
        //                ent,
        //                scene_id,
        //                default_image,
        //                hovering_image,
        //                clicked_image,
        //                pos,
        //                size,
        //                visible,
        //                center
        //            );
        //        }
        //        else {
        //            this->add_component<tasy::button>(
        //                ent,
        //                scene_id,
        //                default_image,
        //                hovering_image,
        //                clicked_image,
        //                visible
        //            );
        //        }
        //        
        //    }
        //);

        ////______________Image2D______________

        //lua_state.new_usertype<tasy::image2d>("Image2d");


        //lua_component_registry->register_component_type<sol::table>("image2d",
        //    [this](tasy::entity ent, sol::table data) {

        //        tasy::panel scene_id = data["scene_id"];
        //        std::string image_name = data["image_name"];
        //        
        //        bool visible = data.get_or("visible", true);

        //        //ExtraParameters
        //        if (data["pos"].valid() && data["size"].valid()) {
        //            tasy::vec2_f32 pos = data["pos"];
        //            tasy::vec2_f32 size = data["size"];
        //            bool center = data.get_or("center", false);

        //            this->add_component<tasy::image2d>(
        //                ent,
        //                scene_id,
        //                image_name,
        //                pos,
        //                size,
        //                visible,
        //                center
        //            );
        //        }
        //        else {
        //            this->add_component<tasy::image2d>(
        //                ent,
        //                scene_id,
        //                image_name,
        //                visible
        //            );
        //        }

        //        
        //    }
        //);

        ////______________Rect______________

        //lua_state.new_usertype<tasy::rect>("Rect",
        //    sol::constructors<tasy::rect()>()
        //);

        //lua_component_registry->register_component_type<tasy::rect>("rect",
        //    [this](tasy::entity ent, tasy::rect data) {
        //        this->add_component<tasy::rect>(ent, data);
        //    }
        //);
    }

    void engine::initialize_physics_component_lua()
    {
        ////______________RB_Static______________

        //lua_state.new_usertype<tasy::rigidbody_static>("Rigidbody_static",
        //    sol::constructors<tasy::rigidbody_static()>()
        //);

        //lua_component_registry->register_component_type<tasy::rigidbody_static>("rigidbody_static",
        //    [this](tasy::entity ent, tasy::rigidbody_static data) {
        //        this->add_component<tasy::rigidbody_static>(ent, data);
        //    }
        //);

        ////______________Velocity______________

        //lua_state.new_usertype<tasy::velocity>("Velocity",
        //    sol::constructors<tasy::velocity()>()
        //);

        //lua_component_registry->register_component_type<tasy::velocity>("velocity",
        //    [this](tasy::entity ent, tasy::velocity data) {
        //        this->add_component<tasy::velocity>(ent, data);
        //    }
        //);

        ////______________RB_Dynamic______________

        //lua_state.new_usertype<tasy::rigidbody_dynamic>("Rigidbody_dynamic",
        //    sol::constructors<tasy::rigidbody_dynamic()>()
        //);

        //lua_component_registry->register_component_type<tasy::rigidbody_dynamic>("rigidbody_dynamic",
        //    [this](tasy::entity ent, tasy::rigidbody_dynamic data) {
        //        this->add_component<tasy::rigidbody_dynamic>(ent, data);
        //    }
        //);

        ////______________RB_Kinematic______________

        //lua_state.new_usertype<tasy::rigidbody_kinematic>("Rigidbody_kinematic",
        //    sol::constructors<tasy::rigidbody_kinematic()>()
        //);

        //lua_component_registry->register_component_type<tasy::rigidbody_kinematic>("rigidbody_kinematic",
        //    [this](tasy::entity ent, tasy::rigidbody_kinematic data) {
        //        this->add_component<tasy::rigidbody_kinematic>(ent, data);
        //    }
        //);

        ////______________Box_Collider______________

        //lua_state.new_usertype<tasy::collider_box>("Collider_box",
        //    sol::constructors<tasy::collider_box()>()
        //);

        //lua_component_registry->register_component_type<tasy::collider_box>("collider_box",
        //    [this](tasy::entity ent, tasy::collider_box data) {
        //        this->add_component<tasy::collider_box>(ent, data);
        //    }
        //);

        ////______________Sphere_Collider______________

        //lua_state.new_usertype<tasy::collider_sphere>("Collider_sphere",
        //    sol::constructors<tasy::collider_sphere()>()
        //);

        //lua_component_registry->register_component_type<tasy::collider_sphere>("collider_sphere",
        //    [this](tasy::entity ent, tasy::collider_sphere data) {
        //        this->add_component<tasy::collider_sphere>(ent, data);
        //    }
        //);

        ////______________Capsule_Collider______________

        //lua_state.new_usertype<tasy::collider_capsule>("Collider_capsule",
        //    sol::constructors<tasy::collider_capsule()>()
        //);

        //lua_component_registry->register_component_type<tasy::collider_capsule>("collider_capsule",
        //    [this](tasy::entity ent, tasy::collider_capsule data) {
        //        this->add_component<tasy::collider_capsule>(ent, data);
        //    }
        //);

        ////______________Box_Sensor______________

        //lua_state.new_usertype<tasy::sensor_box>("Sensor_box",
        //    sol::constructors<tasy::sensor_box()>()
        //);

        //lua_component_registry->register_component_type<tasy::sensor_box>("sensor_box",
        //    [this](tasy::entity ent, tasy::sensor_box data) {
        //        this->add_component<tasy::sensor_box>(ent, data);
        //    }
        //);

        ////______________Sphere_Sensor______________

        //lua_state.new_usertype<tasy::sensor_sphere>("Sensor_sphere",
        //    sol::constructors<tasy::sensor_sphere()>()
        //);

        //lua_component_registry->register_component_type<tasy::sensor_sphere>("sensor_sphere",
        //    [this](tasy::entity ent, tasy::sensor_sphere data) {
        //        this->add_component<tasy::sensor_sphere>(ent, data);
        //    }
        //);

        ////______________Capsule_Sensor______________

        //lua_state.new_usertype<tasy::sensor_capsule>("Sensor_capsule",
        //    sol::constructors<tasy::sensor_capsule()>()
        //);

        //lua_component_registry->register_component_type<tasy::sensor_capsule>("sensor_capsule",
        //    [this](tasy::entity ent, tasy::sensor_capsule data) {
        //        this->add_component<tasy::sensor_capsule>(ent, data);
        //    }
        //);

        ////______________Plane_Collider______________

        //lua_state.new_usertype<tasy::collider_plane>("Collider_plane",
        //    sol::constructors<tasy::collider_plane()>()
        //);

        //lua_component_registry->register_component_type<tasy::collider_plane>("collider_plane",
        //    [this](tasy::entity ent, tasy::collider_plane data) {
        //        this->add_component<tasy::collider_plane>(ent, data);
        //    }
        //);

        ////______________Collision_data______________

        //lua_state.new_usertype<tasy::collision_data>("Collision_data",
        //    sol::constructors<tasy::collision_data()>()
        //);

        //lua_component_registry->register_component_type<tasy::collision_data>("collision_data",
        //    [this](tasy::entity ent, tasy::collision_data data) {
        //        this->add_component<tasy::collision_data>(ent, data);
        //    }
        //);

    }

    void engine::initialize_engine_component_lua() {


        initialize_general_component_lua();

        initialize_audio_component_lua();

        initialize_UI_component_lua();

        initialize_physics_component_lua();
    }

#pragma endregion

#pragma region Audio

    bool engine::play_sound(tasy::entity entID)
    {
        bool sound_played = engine_audio.play_sound(engine_ecs_system, entID);
        return sound_played;
    }

    TASY_API void engine::play_event(tasy::entity entID)
    {
        auto& evt = engine_ecs_system.find<tasy::event>(ecs::EVENT_CMP_ID, entID);
        engine_audio.load_event(evt);
        engine_audio.play_event(audio::event_handle{ evt.instance });
    }

    TASY_API bool engine::set_event_parameter(tasy::entity entID, const std::string& parameter_name, float f_value) {

        auto& evt = engine_ecs_system.find<tasy::event>(ecs::EVENT_CMP_ID, entID);
        bool parameter_changed = engine_audio.set_event_parameter(audio::event_handle{ evt.instance }, parameter_name, f_value);
        return parameter_changed;
    }

    TASY_API bool engine::get_event_parameter(tasy::entity entID, const std::string& parameter_name, float &f_value) {

        auto& evt = engine_ecs_system.find<tasy::event>(ecs::EVENT_CMP_ID, entID);
        bool parameter_changed = engine_audio.get_event_parameter(audio::event_handle{ evt.instance }, parameter_name, f_value);
        return parameter_changed;
    }

    TASY_API void engine::audio_update()
    {
        engine_audio.update();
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

    void engine::update_all_buttons()
    {
        std::pair<int, int> screen_size = get_screen_size();
        auto buttons_view = engine_ecs_system.iter_leading<tasy::button&, const tasy::image2d&, const tasy::rect&>(
            ecs::BUTTON_CMP_ID,
            ecs::IMAGE2D_CMP_ID,
            ecs::RECT_CMP_ID
        );
        for (auto [entity_id, button, image, rect] : buttons_view) {
            if (!image.visible || !engine_rendering_system.backend.tasy_ui.is_panel_visible(get_image_panel(entity_id))) continue;
            // FIXME: choose
            if (rect.center)
                engine_input.update_button_centered(button, rect, screen_size.first, screen_size.second);
            else
                engine_input.update_button_corner(button, rect, screen_size.first, screen_size.second);
        }
    }

    /*TASY_API void engine::update_button(tasy::entity ent, int screen_w, int screen_h)
    {
        auto& btn = find_component<tasy::button>(tasy::ecs::BUTTON_CMP_ID, ent);

        auto& rect = find_component<tasy::rect>(tasy::ecs::RECT_CMP_ID, ent);

        engine_input.update_button(btn, rect, screen_w, screen_h);
    }*/

#pragma endregion

#pragma region physics

    void engine::create_physical_world() {
        physics_api::create_world(engine_physics_engine);
    }
    /**
     * Adds a force/torque to be applied to an entity next simulation step
     */
    void engine::add_force(tasy::entity entity, vec3_f32 force, force_mode mode) {
        physics_api::add_force(entity, physical_world, force, mode);
    }
    void engine::add_torque(tasy::entity entity, vec3_f32 torque, force_mode mode) {
        physics_api::add_torque(entity, physical_world, torque, mode);
    }

    void engine::update_physics() {
        physics_api::update_now(engine_ecs_system, physical_world, engine_physics_system);
    }

    void engine::lock_rb_dynamic_axis(tasy::entity entity, bool state, tasy::Axis_Lock axis_lock) {
        physics_api::lock_axis(entity, state, axis_lock, engine_physics_engine);
    }

    bool engine::check_raycast(const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance)
    {
        return physics_api::check_raycast(engine_physics_engine, origin, dir, distance, hitEntity, hitDistance);
    }

    bool engine::check_sphere_overlap(const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities)
    {
        return physics_api::check_sphere_overlap(engine_physics_engine, center, radius, hitEntities);
    }
    bool engine::check_box_overlap(const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities)
    {
        return physics_api::check_box_overlap(engine_physics_engine, center, halfSide, hitEntities);
    }
    bool engine::check_capsule_overlap(const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities)
    {
        return physics_api::check_capsule_overlap(engine_physics_engine, center, radius, halfHeight, hitEntities);
    }

    void engine::set_screen_size(vec2<int> window_size) {
		engine_rendering_system.backend.set_screen_size(window_size);
        //engine_input.
    }


#pragma endregion

    
}