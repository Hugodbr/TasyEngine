#pragma once
#include <tasy_audio.hpp>
#include <tasy_input.hpp>

#include <backend/tasy_physics_engine.hpp>
#include <frontend/tasy_physics_api.hpp>
#include <frontend/tasy_physics_system.hpp>
#include <frontend/world/tasy_physics_worlds.hpp>
#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>
#include <frontend/components/tasy_physics_sensors.hpp>

#include "tasy_api.hpp"
#include "tasy_lua_user.hpp"

#include <windows.h>
#include <frontend/tasy_rendering_frontend.hpp>

#include <chrono>
#include <tasy_position.hpp>
#include <tasy_velocity.hpp>
#include <tasy_acceleration.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_aabb.hpp>
#include <cassert>

namespace tasy {
    
    // Different resource types that can be loaded with engine::load
    enum TASY_RESOURCE_TYPE {
        //MESH, // Render3D
        //IMAGE, // Render2D
        //MATERIAL, // Render2D
        //BUTTON, // Render2D
        SOUND, // Sound
        BANK, // Music
    };
    struct engine {

        /**
         * Called once at the the start of the engine main
         */
        void init();

        /**
         * Called once each frame until the game is ordered to stop
         */
        bool update();

        /**
         * Called once at the end of the main, right before closing.
         */
        void fixed_update();

        TASY_API static engine& get_engine();

        // Prevent copying and assignment
        engine(const engine&) = delete;
        engine& operator=(const engine&) = delete;

        TASY_API std::pair<int,int> get_screen_size();

        void set_target_fps(int fps);

        void cleanup();

#pragma region resources

        template <typename T>
        tasy::resource add_resource(T&& resource);
        template <typename T>
        tasy::resource add_resource(const T& resource);
        template <typename T, typename ...Args>
        tasy::resource add_resource(Args&& ...args);
        template <typename T>
        T& find_resource(const resource resource_id);
        template <typename T>
        const T& find_resource(const resource resource_id) const;
        template <typename T>
        auto find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;
        template <typename T>
        void destroy_resource(tasy::resource);

        /**
         * Loads a resource from the path given by resource_name. Returns whether the load was succesful
        TODO: si vamos a usar el typename como cosa que distinga, el enum o sobra, o es para redundancia, y habría que checar si coincide en cada caso o lanzar excepción
        Lo que parece un poco más coñazo. Por mi parte quitaría el enum
        */
        template <typename T>
        bool load(const T& component, TASY_RESOURCE_TYPE resource_type) {
            bool load_result = false;
            /*
            if (resource_type == tasy::MESH) {
                //Todavia no hay componente mesh y no se si lo habra asi que lo dejamos asi por ahora
                //load_result = loquesea.load_mesh(resource_name);
                tasy::unimplemented_fail("Mesh loading is not yet implemented");
            }
            else if (resource_type == tasy::IMAGE) {
                tasy::unimplemented_fail("Image loading is not yet implemented");
            }
            else if (resource_type == tasy::MATERIAL) {
                //load_result = TasyUI::crearMaterial(resource_name);
                tasy::unimplemented_fail("Material loading is not yet implemented");
            }
            
            else 
            */
            if constexpr (std::is_same_v<T, tasy::speaker>) {
                if (resource_type == SOUND) {   //No estoy segura de si este if es necesario
                    engine_audio.load_sound(component);
                    load_result = true;
                }
            }
            else if constexpr (std::is_same_v<T, tasy::bank>) {
                if (resource_type == BANK) {
                    engine_audio.load_bank(component);
                    load_result = true;
                }
            }
            else{
                tasy::debugbreak_fail_message("resource_type in call to load is not a valid TASY_RESOURCE_TYPE");
            }

            if (!load_result) tasy::debugbreak_fail_message("Failed to load resource named \"" + std::string("en proceso") + "\"");

            return load_result;
        }

#pragma endregion
        

        TASY_API void set_as_main_camera(tasy::entity);


#pragma region entities

        /**
         * Creates an entity and returns its id.
         * The id is needed to add components, or erase it.
         * Return value: id of the new entity
         */
        TASY_API tasy::entity create_entity();
        /**
         * Creates an entity and returns its id.
         * The id is needed to add components, or erase it.
         * Return value: id of the new entity
         * Adittionaly adds a position, scale, orientation, velocity and acceleration component to the entity with default values
         */
        TASY_API tasy::entity create_entity_with_motion();
        /**
         * Removes collider from entity
         */
        TASY_API void remove_collider_from_entity(const tasy::entity);
        /**
         * Removes sensor from entity
         */
        TASY_API void remove_sensor_from_entity(const tasy::entity);
        /**
         * Removes all physics associated components such as:
         * Any rididbody
         * Any collider
         * Any sensor
         * Material if has
         * Motion components (velocity & acceleration) are not removed
         */
        TASY_API void remove_all_physics_components_from_entity(const tasy::entity);
        /**-
         * Erases the entity with the given id
		 * Erasing an entity with components will leave dangling components in memory, so make sure to erase all components of the entity before erasing the entity itself
         */
        TASY_API void erase_entity(const tasy::entity);
        bool erase_components_with_extra_steps_needed(const tasy::entity ent_id);
		//void erase_all_entity_components(tasy::entity ent_id);


        TASY_API void set_rendering_entity_visibility(const tasy::entity ent, const bool visible);
        TASY_API bool get_rendering_entity_is_visible(const tasy::entity ent);
        TASY_API void toggle_rendering_entity_visibility(const tasy::entity ent);

#pragma endregion

#pragma region components

        template <typename T>
        tasy::component register_component();
        /**
         * Before being able to attach any component to an entity its nedeed to register that type of component
         * Several componentes may have the same underlying type. Different components are only differenced by its id
         * Return value: id of the new component type
         */
        template <typename T>
        tasy::component register_component_with_scripting(const std::string& lua_name, const std::string& registry_name, auto lua_usertype);

        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If the entity did not have a component of that type, the component will be initialized with the data given in component_value.
         * Otherwise, the application will abort with a failure.
         */
        template <typename T>
        void add_component(tasy::entity ent_id, T&& component_value);
        template <typename T>
        void add_component(tasy::entity ent_id, const T& component_value);
        template <typename T, typename ...Params>
        T &emplace_component(tasy::entity ent_id, Params&& ...params);


        template <typename T>
        tasy::component get_component() const;
        template <typename T>
        auto get_component_ok() const -> std::optional<tasy::component>;
        
        template <typename T>
        bool has_component(tasy::entity ent_id) const;
        /**
         * returns a reference to the component of cmp_id type of the entity ent_id.
         * If neither of those is registered, or the entity has not such component, this function will throw an error.
         */
        template <typename T>
        T& find_component(tasy::entity ent_id);

        /**
         * returns a const reference to the component of cmp_id type of the entity ent_id.
         * If neither of those is registered, or the entity has not such component, this function will throw an error.
         */
        template <typename T>
        const T& find_component(tasy::entity ent_id) const;
        /**
         * returns a reference to the component of cmp_id type of the entity ent_id.
         * If neither of those is registered, or the entity has not such component, this function will return std::nullptr
         * (find info in std::optional https://en.cppreference.com/w/cpp/utility/optional.html).
         */
        template <typename T>
        auto find_component_ok(tasy::entity ent_id) -> std::optional<std::reference_wrapper<T>>;
        /**
         * returns a constant reference to the component of cmp_id type of the entity ent_id.
         * If neither of those is registered, or the entity has not such component, this function will return std::nullptr
         * (find info in std::optional https://en.cppreference.com/w/cpp/utility/optional.html).
         */
        template <typename T>
        auto find_component_ok(tasy::entity ent_id) const -> std::optional<std::reference_wrapper<const T>>;


		template<typename T>
        void erase_component(tasy::entity ent_id);
        template<>
        void erase_component<tasy::rigidbody_kinematic>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::rigidbody_static>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::rigidbody_dynamic>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::collider_box>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::collider_sphere>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::collider_capsule>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::sensor_box>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::sensor_sphere>(tasy::entity ent_id) = delete;
        template<>
        void erase_component<tasy::sensor_capsule>(tasy::entity ent_id) = delete;

        /**
         * Erases the component of cmp_id type of the ent_id entity
         * Return value: returns true if the component was present and erased
         */
        template <typename T>
        bool erase_component_ok(tasy::entity ent_id);
        template<>
        bool erase_component_ok<tasy::rigidbody_kinematic>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::rigidbody_static>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::rigidbody_dynamic>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::collider_box>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::collider_sphere>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::collider_capsule>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::sensor_box>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::sensor_sphere>(tasy::entity ent_id) = delete;
        template<>
        bool erase_component_ok<tasy::sensor_capsule>(tasy::entity ent_id) = delete;

        /**
         * Use this function when cmp_id component type is no longer needed.
         * This method will throw an exception if there is still any entity with a component of this type attached
         * Trying to create a component of that cmp_id after this function will result in an error
         */
        template <typename T>
        void unregister_component();

        template <typename ...Ts>
        view<Ts...> iter();
        template <typename ...Ts>
        view<Ts...> iter() const;
        template <typename ...Ts>
        view_leading<Ts...> iter_leading();
        template <typename ...Ts>
        view_leading<Ts...> iter_leading() const;
#pragma endregion

#pragma region bundles
        template <> void add_component<tasy::uitext>(tasy::entity entity, const tasy::uitext &text) = delete;
        template <> void add_component<tasy::uitext>(tasy::entity entity, tasy::uitext &&text) = delete;
        template <> tasy::uitext& emplace_component<tasy::uitext, tasy::uitext&&>(tasy::entity entity, tasy::uitext &&text) = delete;
        template <> tasy::uitext& emplace_component<tasy::uitext, const tasy::uitext&>(tasy::entity entity, const tasy::uitext &text) = delete;
        TASY_API auto add_component_text(
            const tasy::entity entity, const tasy::panel panel, const tasy::uitext_descriptor &text, const tasy::rect &rect
        ) -> tasy::uitext&;
        TASY_API auto add_component_bundle_text(
            const tasy::entity entity, const tasy::panel panel, const tasy::uitext_descriptor &text, tasy::rect &&rect
        ) -> std::pair<tasy::rect&, tasy::uitext&>;


        template <> void add_component<tasy::speaker>(tasy::entity entity, const tasy::speaker &speaker) = delete;
        template <> void add_component<tasy::speaker>(tasy::entity entity, tasy::speaker &&speaker) = delete;
        template <> tasy::speaker& emplace_component<tasy::speaker, tasy::speaker&&>(tasy::entity entity, tasy::speaker &&speaker) = delete;
        template <> tasy::speaker& emplace_component<tasy::speaker, const tasy::speaker&>(tasy::entity entity, const tasy::speaker &speaker) = delete;
        template <> void add_component<tasy::speaker_core>(tasy::entity entity, const tasy::speaker_core &speaker) = delete;
        template <> void add_component<tasy::speaker_core>(tasy::entity entity, tasy::speaker_core &&speaker) = delete;
        template <> tasy::speaker_core& emplace_component<tasy::speaker_core, tasy::speaker_core&&>(tasy::entity entity, tasy::speaker_core &&speaker) = delete;
        template <> tasy::speaker_core& emplace_component<tasy::speaker_core, const tasy::speaker_core&>(tasy::entity entity, const tasy::speaker_core &speaker) = delete;
        template <typename Speaker = tasy::speaker, typename SpeakerCore = tasy::speaker_core>
        auto add_component_bundle_speaker(
            const tasy::entity entity, Speaker &&speaker, SpeakerCore &&core
        ) -> std::optional<std::reference_wrapper<tasy::speaker_spatial>>;

        
        template <typename Position = tasy::position, typename Orientation = tasy::orientation, typename Scale = tasy::scale>
        auto add_component_bundle_transform(const tasy::entity entity, Position &&position, Orientation &&orientation, Scale &&scale) -> void;


        template <> void add_component<tasy::node>(tasy::entity entity, const tasy::node &node) = delete;
        template <> void add_component<tasy::node>(tasy::entity entity, tasy::node &&node) = delete;
        template <> tasy::node& emplace_component<tasy::node, tasy::node&&>(tasy::entity entity, tasy::node &&node) = delete;
        template <> tasy::node& emplace_component<tasy::node, const tasy::node&>(tasy::entity entity, const tasy::node &node) = delete;
        TASY_API auto add_component_node_visible(const tasy::entity entity) -> tasy::node&;
        TASY_API auto add_component_node_invisible(const tasy::entity entity) -> tasy::node&;
        
        template <> void add_component<tasy::camera>(tasy::entity entity, const tasy::camera &camera) = delete;
        template <> void add_component<tasy::camera>(tasy::entity entity, tasy::camera &&camera) = delete;
        template <> tasy::camera& emplace_component<tasy::camera, tasy::camera&&>(tasy::entity entity, tasy::camera &&camera) = delete;
        template <> tasy::camera& emplace_component<tasy::camera, const tasy::camera&>(tasy::entity entity, const tasy::camera &camera) = delete;
        TASY_API auto add_component_camera(const tasy::entity entity, const tasy::camera_descriptor &camera_desc, const tasy::node &node) -> tasy::camera&;
        TASY_API auto add_component_bundle_camera(const tasy::entity entity, const tasy::camera_descriptor &camera_desc) -> std::pair<tasy::camera&, tasy::node&>;


        template <> void add_component<tasy::light>(tasy::entity entity, const tasy::light &light) = delete;
        template <> void add_component<tasy::light>(tasy::entity entity, tasy::light &&light) = delete;
        template <> tasy::light& emplace_component<tasy::light, tasy::light&&>(tasy::entity entity, tasy::light &&light) = delete;
        template <> tasy::light& emplace_component<tasy::light, const tasy::light&>(tasy::entity entity, const tasy::light &light) = delete;
        TASY_API auto add_component_light(const tasy::entity entity, const tasy::light_descriptor &light_desc, const tasy::node &node) -> tasy::light&;
        TASY_API auto add_component_bundle_light(const tasy::entity entity, const tasy::light_descriptor &light_desc) -> std::pair<tasy::light&, tasy::node&>;


        template <> void add_component<tasy::rendering_entity>(tasy::entity entity, const tasy::rendering_entity &rendering_entity) = delete;
        template <> void add_component<tasy::rendering_entity>(tasy::entity entity, tasy::rendering_entity &&rendering_entity) = delete;
        template <> tasy::rendering_entity& emplace_component<tasy::rendering_entity, tasy::rendering_entity&&>(tasy::entity entity, tasy::rendering_entity &&rendering_entity) = delete;
        template <> tasy::rendering_entity& emplace_component<tasy::rendering_entity, const tasy::rendering_entity&>(tasy::entity entity, const tasy::rendering_entity &rendering_entity) = delete;
        TASY_API auto add_component_rendering_entity(
            const tasy::entity entity, const tasy::rendering_entity_descriptor &desc, const tasy::node &node
        ) -> tasy::rendering_entity&;
        TASY_API auto add_component_bundle_rendering_entity(
            const tasy::entity entity, const tasy::rendering_entity_descriptor &desc
        ) -> std::pair<tasy::rendering_entity&, tasy::node&>;
        TASY_API auto add_component_bundle_rendering_entity_aabb(
            const tasy::entity entity, const tasy::rendering_entity_descriptor &desc
        ) -> std::tuple<tasy::rendering_entity&, tasy::node&, tasy::aabb&>;


        template <> void add_component<tasy::world_image>(tasy::entity entity, const tasy::world_image &world_image) = delete;
        template <> void add_component<tasy::world_image>(tasy::entity entity, tasy::world_image &&world_image) = delete;
        template <> tasy::world_image& emplace_component<tasy::world_image, tasy::world_image&&>(tasy::entity entity, tasy::world_image &&world_image) = delete;
        template <> tasy::world_image& emplace_component<tasy::world_image, const tasy::world_image&>(tasy::entity entity, const tasy::world_image &world_image) = delete;
        TASY_API auto add_component_world_image(
            const tasy::entity entity, const tasy::world_image_descriptor &image_desc, const tasy::node &node
        ) -> tasy::world_image&;
        TASY_API auto add_component_bundle_world_image(
            const tasy::entity entity, const tasy::world_image_descriptor &image_desc
        ) -> std::pair<tasy::world_image&, tasy::node&>;


        template <> void add_component<tasy::particle_generator>(tasy::entity entity, const tasy::particle_generator &generator) = delete;
        template <> void add_component<tasy::particle_generator>(tasy::entity entity, tasy::particle_generator &&generator) = delete;
        template <> tasy::particle_generator& emplace_component<tasy::particle_generator, tasy::particle_generator&&>(tasy::entity entity, tasy::particle_generator &&generator) = delete;
        template <> tasy::particle_generator& emplace_component<tasy::particle_generator, const tasy::particle_generator&>(tasy::entity entity, const tasy::particle_generator &generator) = delete;
        TASY_API auto add_component_particle_generator(
            const tasy::entity entity, const tasy::particle_generator_descriptor &generator_desc, const tasy::node &node
        ) -> tasy::particle_generator&;
        TASY_API auto add_component_bundle_particle_generator(
            const tasy::entity entity, const tasy::particle_generator_descriptor &generator_desc
        ) -> std::pair<tasy::particle_generator&, tasy::node&>;

#pragma endregion


        //Prefer set sky plane over this
        TASY_API void set_sky_dome(const std::string& png_path, float curvature = 5.0f, float tiling = 8.0f, float distance = 4000.0f, bool draw_first = true);
        // 0 <= bow < 1
        TASY_API void set_sky_plane(const std::string& png_path, float scale = 1000.0f, float tiling = 1.0f, float distance = 4000.0f, float bow = 0, bool draw_first = true, int x_segments = 1, int y_segments = 1);


		//After this call, width of the entity will be measure, the rest of the dimensions will be scaled proportionally
        void scale_proportionally_to_width(tasy::entity id, float measure);
        //After this call, width of the entity will be measure, the rest of the dimensions will be scaled proportionally
        void scale_proportionally_to_height(tasy::entity id, float measure);
        //After this call, width of the entity will be measure, the rest of the dimensions will be scaled proportionally
        void scale_proportionally_to_depth(tasy::entity id, float measure);


#pragma region UI
        TASY_API tasy::panel get_image_panel(tasy::entity ent_id);
        TASY_API tasy::panel add_new_panel(bool initial_state_is_visible = false);
        TASY_API void set_panel_visible(const tasy::panel, const bool visible);
        TASY_API void hide_all_panels();
        TASY_API void show_all_panels();
        TASY_API void show_only_one_panel(const tasy::panel);
        TASY_API void erase_panel(tasy::panel);
#pragma endregion

#pragma region RENDERING 3D
        //Pauses animations and particle generators
        TASY_API void pause_render_update();
        TASY_API void resume_render_update();
        TASY_API void stop_all_entity_animations(tasy::entity ent_id);
        TASY_API void play_animation(tasy::entity ent_id, std::string anim_name);
        TASY_API void stop_animation(tasy::entity ent_id, std::string anim_name);
        TASY_API std::vector<std::string> get_all_entity_animations(tasy::entity ent_id);
        TASY_API std::vector<std::string> get_all_entity_animations_currently_playing(tasy::entity ent_id);
#pragma endregion
        
        /**
         * @note utility functions can be sourced OUTSIDE of engine struct, it is already pretty cluttered
         * This function is a good candidate being declared and defined not as a member function of `tasy::engine`
         * @example
         * ```c++
          * // somewhere in a utility header
          * 
          * // could still be
          * // tasy_engine.hpp
          * // but outside of the engine struct
          * 
          * // or
          * // tasy_transform.hpp 
          * void look_towards_point(tasy::engine &engine, tasy::entity ent, vec3_f32 point, vec3_f32 upwards = vec3_f32{ 0.0f,1.0f,0.0f });
          *
          * // somewhere in a utility source file: tasy_engine.cpp or tasy_transform.cpp
          * // note now we take engine as `tasy::engine&` parameter, so we can use its functions to get and set components
          * void look_towards_point(tasy::engine &engine, tasy::entity ent, vec3_f32 point, vec3_f32 upwards) {
          *     //implementation of the function
          * }
          *
          * //somewhere in the game code
         */
        TASY_API void look_towards_point(tasy::entity ent, vec3_f32 point, vec3_f32 upwards = vec3_f32{ 0.0f,1.0f,0.0f });
        TASY_API void look_towards_entity(tasy::entity ent, tasy::entity entity, vec3_f32 upwards = vec3_f32{ 0.0f,1.0f,0.0f });
		TASY_API void look_towards_direction(tasy::entity ent, vec3_f32 direction, vec3_f32 upwards = vec3_f32{ 0.0f,1.0f,0.0f });
        
        /**
         * Sets entity orientation from Euler angles in radians around local X, Y and then Z axes.
         */
        void set_orientation_euler_xyz_radians(tasy::entity ent, vec3_f32 euler_radians);
        /**
         * Sets entity orientation from Euler angles in degrees around local X, Y and then Z axes.
         */
        TASY_API void set_orientation_euler_xyz(tasy::entity ent, vec3_f32 euler_degrees);
        /**
         * Rotates entity orientation by Euler angles in degrees around local X, Y and then Z axes.
         */
        TASY_API void rotate_orientation_euler_xyz(tasy::entity ent, vec3_f32 euler_degrees);


        TASY_API tasy::vec3_f32 forward(tasy::orientation ori);
        TASY_API tasy::vec3_f32 right(tasy::orientation ori);
        TASY_API tasy::vec3_f32 forward_projected(tasy::orientation ori);
        TASY_API tasy::vec3_f32 right_projected(tasy::orientation ori);

        /**
         * Creates a new scene on the engine, only visible objects are assigned to a scene.
         * Scenes are treated like a stack. The one active is the upper one, and the only operations possible are push or pop to the top of the scene stack
         * Return value: the scene identifier
         */
        TASY_API scene create_and_push_scene();
        /**
         * Pops the current scene from the scene stack, the scene directly under this scene on the stack will become the active scene
         * If at the end of a frame the number of scenes on the stack is zero the game will close
         */
        //TASY_API scene pop_scene();

        /**
         * After this function is called the game loop will cease and cleanup() will be called. Calling end_game() in the process
         */
        TASY_API void demand_exit();

        TASY_API tasy::vec3_f32 get_AABB_size(tasy::entity ent);

#pragma region Audio

        /**
        * Plays a previously created sound effect.
        * @param key A string corresponding to a previously created sound effect's key.
        * @param loop Whether the sound will play again upon playback completion or not.
        */
        TASY_API bool play_sound(const tasy::entity entID);

        /*
        * Plays a previously created Event.
        * @param event_name is the name of the event that we want to play
        */
        TASY_API void play_event(tasy::entity entID);

        /*
        * Set a event parameter.
        * @param event_name is the name of the event
        * @param parameter name is the name of the parameter that we want to change
        * @param f_value is the new value that we want to change the parameter
        */
        TASY_API bool set_event_parameter(tasy::entity entID, const std::string& parameter_name, float f_value);
        /*
        * Get a event parameter.
        * @param event_name is the name of the event
        * @param parameter name is the name of the parameter that we want to change
        * @param f_value is the new value that we want to change the parameter
        */
        TASY_API bool get_event_parameter(tasy::entity entID, const std::string& parameter_name, float& f_value);

        TASY_API void audio_update();

#pragma endregion

#pragma region Input

        /**
        * Returns whether a specific key is being held down.
        * @param key The key to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_key(tasy::input::Key key);

        /**
        * Returns whether a specific key was pressed down in the last frame.
        * @param key The key to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_key_down(tasy::input::Key key);

        /**
        * Returns whether a specific key was released in the last frame.
        * @param key The key to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_key_up(tasy::input::Key key);

        /**
        * Returns whether a specific mouse button is being held down.
        * @param button The button to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_mouse(tasy::input::mouse_button button);

        /**
        * Returns whether a specific mouse button was pressed down in the last frame.
        * @param button The button to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_mouse_down(tasy::input::mouse_button button);

        /**
        * Returns whether a specific mouse button was released in the last frame.
        * @param button The button to evaluate.
        * @returns The evaluation result as a boolean value.
        */
        TASY_API bool get_mouse_up(tasy::input::mouse_button button);

        /**
        * Returns the current position of the mouse pointer on the screen.
        * @returns The position as a vec2<int> value.
        */
        TASY_API input::screen_position get_mouse_position(void);

        /**
        * Returns the distance traversed by the mouse pointer on the screen since the previous frame.
        * @returns The distance as a vec2<int> value.
        */
        TASY_API input::screen_position get_mouse_delta(void);

        /**
        * Sets the current position of the mouse pointer on the screen to vec2<int> pos.
        */
        TASY_API void set_mouse_position(input::screen_position pos);

        /**
        * Returns the distance traversed by the mouse pointer on the screen since the previous frame.
        * @returns The distance as a vec2<int> value.
        */
        TASY_API void toggle_show_cursor(bool show);

#pragma endregion

#pragma region physics

        /**
         * Already called by default by engine. Can be called to create fresh new physical world.
         */
        TASY_API void create_physical_world();
        /**
         * Destroys physical world. Only do this if physical entities are going to be erased as well. The engine takes care of the destruction when shuts down.
         */
        TASY_API void destroy_physical_world();
        /**
         * Adds a force to be applied to an entity next simulation step. See force_mode for more info.
         */
        TASY_API void add_force(tasy::entity entity, vec3_f32 force, force_mode mode);
        /**
         * Adds a torque to be applied to an entity next simulation step. See force_mode for more info.
         */
        TASY_API void add_torque(tasy::entity entity, vec3_f32 torque, force_mode mode);
        /**
         * Forces an update in physics system so actions have an effect now.
         */
        TASY_API void update_physics();
        /**
         * Get next transform forr a kinematic rigidbody
         */
        TASY_API std::pair<vec3_f32, quaternion_f32> get_next_transform(tasy::entity entity, tasy::position pos_cmp, tasy::velocity vel_cmp, tasy::orientation ori_cmp, tasy::acceleration acc_cmp, tasy::rigidbody_kinematic rb_kin_cmp);
        /**
         * Set physics system to be updated
         */
        TASY_API void set_physics_enable(bool enable);
        /**
         * Set entity to be active or not in physics. Active entities participate on simulation.
         */
        TASY_API void set_entity_active_physics(tasy::entity entity, bool active);
        /**
         * Locks motion for dynamic body axis (linear/angular). See tasy::Axis_Lock
         */
        TASY_API void lock_rb_dynamic_axis(tasy::entity entity, bool state, tasy::Axis_Lock axis_lock);
        /**
         * Enables or disables gravity only for dynamic bodies
         */
        TASY_API void set_gravity_active_for_dynamic(entity ent, bool active);
        /**
         * Raycast collision detection
        */
        TASY_API bool check_raycast(const tasy::vec3<float>& origin, const tasy::vec3<float>& dir, float distance, entity& hitEntity, float& hitDistance);
        /**
          * Overlap Sphere collision detection
         */
        TASY_API bool check_sphere_overlap(const tasy::vec3<float>& center, float radius, std::vector<entity>& hitEntities);
        /**
         * Overlap Box collision detection
        */
        TASY_API bool check_box_overlap(const tasy::vec3<float>& center, const tasy::vec3<float>& halfSide, std::vector<entity>& hitEntities);
        /**
         * Overlap Capsule collision detection
        */
        TASY_API bool check_capsule_overlap(const tasy::vec3<float>& center, float radius, float halfHeight, std::vector<entity>& hitEntities);

        TASY_API void set_screen_size(vec2<int> window_size);

#pragma endregion


#pragma region Lua
        
        TASY_API void load_level(const std::string& level);
        TASY_API void unload_level();
        TASY_API void instantiate(const std::string& path);

#pragma endregion



        inline double get_dt() const { return dt; }
        inline double get_t() const { return t; }
    private:
        engine() = default; // Constructor privado por defecto para el singleton

        std::chrono::steady_clock::time_point last_frame_time_stamp;

        double time_between_fixed_updates = 1.0 / 60.0;
        double time_since_last_fixed_update = 0.0;
        //delta time in milliseconds
        double dt = 0;
        //Time since the start of the aplication in milliseconds
        double t = 0;

        tasy::rendering_frontend engine_rendering_system;
        tasy::ecs engine_ecs_system;
        tasy::audio engine_audio;
        tasy::input engine_input;
        tasy::lua_user engine_lua;

        // Physics
        tasy::physics_engine engine_physics_engine {};
        tasy::physics_system engine_physics_system {};
        tasy::physics_world physical_world {};
        bool physics_enabled = true;

        /**If this variable is false tasy::engine::update will return false, and in doing so the main loop will break, exiting the application*/
        bool game_should_continue = true;
        HMODULE game_plugin;
        //Type definition of all the functions the engine will call from the game
        typedef void game_function(tasy::engine*);
        game_function* init_game=nullptr;
        game_function* update_game=nullptr;
        game_function* end_game=nullptr;
        game_function* fixed_update_game=nullptr;

        void update_all_buttons();
    };
	//-----------------------------TASY ECS OVERLOADS--------------------------------

#pragma region Tasy ECS Overloads components

    template <typename T>
    inline tasy::component engine::register_component() {
        return engine_ecs_system.register_component<T>();
    }
    template <typename T>
    inline tasy::component engine::register_component_with_scripting(const std::string &lua_name, const std::string &registry_name, auto lua_usertype) {
        const tasy::component component = register_component<T>();     
        auto usertype = engine_lua.get_lua_state().new_usertype<T>(lua_name,
            sol::default_constructor
        );

        lua_usertype(usertype);     
        engine_lua.get_lua_component_registry().register_component_type<T>(registry_name,
            // XXX: THIS CAPTURE REQUIRES THAT ENGINE DOES NOT MOVE IN MEMORY
            [this](tasy::entity ent, T data) {
                this->add_component<T>(ent, data);
            }
        );      
        return component;
    }

    template <typename T>
    void engine::add_component(tasy::entity ent_id, T &&component_value) {
        return engine_ecs_system.add_component<T>(ent_id, std::forward<T>(component_value));
    }
    template <typename T>
    void engine::add_component(tasy::entity ent_id, const T& component_value) {
        return engine_ecs_system.add_component<T>(ent_id, component_value);
    }
    template <typename T, typename ...Params>
    T &engine::emplace_component(tasy::entity ent_id, Params&& ...params) {
        return engine_ecs_system.emplace_component<T>(ent_id, std::forward<Params>(params)...);
    }

    template <typename T>
    inline tasy::component engine::get_component() const {
        return engine_ecs_system.get_component<T>();
    }
    template <typename T>
    inline auto engine::get_component_ok() const -> std::optional<tasy::component> {
        return engine_ecs_system.get_component_ok<T>();
    }

    template <typename T>
    inline bool engine::has_component(tasy::entity ent_id) const {
        return engine_ecs_system.has_component<T>(ent_id);
    }

    template <typename T>
    inline T &engine::find_component(tasy::entity ent_id) {
        return engine_ecs_system.find<T>(ent_id);
    }
    template <typename T>
    inline const T &engine::find_component(tasy::entity ent_id) const {
        return engine_ecs_system.find<T>(ent_id);
    }
    template <typename T>
    inline auto tasy::engine::find_component_ok(tasy::entity ent_id) -> std::optional<std::reference_wrapper<T>> {
        return engine_ecs_system.find_ok<T>(ent_id);
    }
    template <typename T>
    inline auto engine::find_component_ok(tasy::entity ent_id) const -> std::optional<std::reference_wrapper<const T>> {
        return engine_ecs_system.find_ok<T>(ent_id);
    }

    // template <typename T, typename... Params>
    // inline void engine::add_component(tasy::entity ent_id, Params &&...p)
    // {
    // Estos ifs se comprueban en tiempo de compilación, por lo que no suponen ningún coste en tiempo de ejecución.
    // Además, al ser constexpr, el hecho de que no se cumpla ninguna condición no es un error, sino que simplemente
    // hace que el bloque de código dentro del else final no se compile.
    // BASE COMPONENTS=========================================================================================================================================================
    //     if constexpr (std::is_same_v<T, tasy::position>) {

    //         add_component<tasy::position>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::orientation>) {

    //         add_component<tasy::orientation>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::scale>) {

    //         add_component<tasy::scale>(ent_id, std::forward<Params>(p)...);
    //     }
    // //PHYSICS COMPONENTS======================================================================================================================================================
    //     else if constexpr (std::is_same_v<T, tasy::velocity>) {

    //         add_component<tasy::velocity>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::acceleration>) {

    //         add_component<tasy::acceleration>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::rigidbody_static>) {
    //         static_assert(
    //             (sizeof...(Params) == 0) ||
    //             (sizeof...(Params) == 1  && (std::is_same_v<std::decay_t<Params>, tasy::rigidbody_static> && ...)),
    //             "rigidbody_static expects zero args or one rigidbody_static!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_rb_cmp(engine_ecs_system, ent_id, physical_world, RigidBodyType::STATIC);
    //         else
    //             physics_api::add_rb_static_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::rigidbody_dynamic>) {
    //         static_assert(
    //             (sizeof...(Params) == 0) ||
    //             (sizeof...(Params) == 1 && (std::is_same_v<std::decay_t<Params>, tasy::rigidbody_dynamic> && ...)),
    //             "rigidbody_dynamic expects zero args or one rigidbody_dynamic!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_rb_cmp(engine_ecs_system, ent_id, physical_world, RigidBodyType::DYNAMIC);
    //         else
    //             physics_api::add_rb_dynamic_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::rigidbody_kinematic>) {
    //         static_assert(
    //             (sizeof...(Params) == 0) ||
    //             (sizeof...(Params) == 1 && (std::is_same_v<std::decay_t<Params>, tasy::rigidbody_kinematic> && ...)),
    //             "rigidbody_kinematic expects zero args or one rigidbody_kinematic!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_rb_cmp(engine_ecs_system, ent_id, physical_world, RigidBodyType::KINEMATIC);
    //         else
    //             physics_api::add_rb_kinematic_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::collider_box>) {
    //         static_assert(
    //             (sizeof...(Params) == 0 || (sizeof...(Params) == 1
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::collider_box> && ...))),
    //             "collider_box expects one collider_box or no additional arguments if the intent is to use AABB size!!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::BOX,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id)
    //             );
    //         else
    //             physics_api::add_box_collider_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::collider_sphere>) {
    //         static_assert(
    //             (sizeof...(Params) == 0 || (sizeof...(Params) == 1
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::collider_sphere> && ...))),
    //             "collider_sphere expects one collider_sphere or no additional arguments if the intent is to use AABB size!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::SPHERE,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id)
    //             );
    //         else
    //             physics_api::add_sphere_collider_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::collider_capsule>) {
    //         static_assert(
    //             (sizeof...(Params) == 0 || (sizeof...(Params) == 1
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::collider_capsule> && ...))),
    //             "collider_capsule expects one collider_capsule or no additional arguments if the intent is to use AABB size!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::CAPSULE,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id)
    //             );
    //         else
    //             physics_api::add_capsule_collider_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::sensor_box>) {
    //         static_assert(
    //             ((sizeof...(Params) == 0 || ((sizeof...(Params) == 1)
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::sensor_box> && ...)))),
    //                 "sensor_box expects one sensor_box or no additional arguments if the intent is to use AABB size!"
    //                 );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::BOX,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id
    //                 ), true);
    //         else
    //             physics_api::add_box_sensor_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::sensor_sphere>) {
    //         static_assert(
    //             ((sizeof...(Params) == 0 || ((sizeof...(Params) == 1)
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::sensor_sphere> && ...)))),
    //                 "sensor_sphere expects one sensor_sphere or no additional arguments if the intent is to use AABB size!"
    //                 );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::SPHERE,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id
    //                 ), true);
    //         else
    //             physics_api::add_sphere_sensor_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::sensor_capsule>) {
    //         static_assert(
    //             ((sizeof...(Params) == 0 || ((sizeof...(Params) == 1)
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::sensor_capsule> && ...)))),
    //                 "sensor_capsule expects one sensor_capsule or no additional arguments if the intent is to use AABB size!"
    //                 );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_collider_cmp(engine_ecs_system, ent_id, physical_world, geometry_type::SPHERE,
    //                 engine_rendering_system.backend.get_bounding_box_size(
    //                     engine_ecs_system.find<tasy::rendering_entity>(ent_id).rendering_entity_id
    //                 ), true);
    //         else
    //             physics_api::add_capsule_sensor_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::physics_material>) {
    //         static_assert(
    //             ((sizeof...(Params) == 0 || ((sizeof...(Params) == 1)
    //                 && (std::is_same_v<std::decay_t<Params>, tasy::physics_material> && ...)))),
    //             "physics_material expects one physics_material or no additional arguments if the intent is to use default material!"
    //             );
    //         if constexpr (sizeof...(Params) == 0)
    //             physics_api::add_default_material_cmp(engine_ecs_system, ent_id, physical_world);
    //         else
    //             physics_api::add_material_cmp(engine_ecs_system, ent_id, physical_world, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::collision>) {
    //         add_component<tasy::collision>(ecs::COLLISION_ID, ent_id, std::forward<Params>(p)...);
    //     }
    // //RENDERING COMPONENTS=========================================================================================================================================================
        
    //     else if constexpr (std::is_same_v<T, tasy::node>) {
    //         engine_rendering_system.create_node(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::camera>) {
    //         engine_rendering_system.create_camera(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::light>) {
    //         engine_rendering_system.create_light(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::rendering_entity>) {
    //         engine_rendering_system.create_rendering_entity(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::world_image>) {
    //         engine_rendering_system.create_world_image(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //         }
    //     else if constexpr (std::is_same_v<T, tasy::particle_generator>) {
	// 		engine_rendering_system.create_particle_generator(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::image2d>) {
    //         engine_rendering_system.add_image(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::button>) {
    //         engine_rendering_system.add_button(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v < T, tasy::uitext>) {
    //         engine_rendering_system.add_text(engine_ecs_system, ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::rect>) {
    //         add_component<tasy::rect>(ent_id, std::forward<Params>(p)...);
    //     }

    // //AUDIO COMPONENTS=========================================================================================================================================================
    //     else if constexpr (std::is_same_v<T, tasy::speaker>) {

    //         speaker& spk(std::forward<Params>(p)...);
    //         add_component<tasy::speaker>(ent_id,spk);

    //         // Añade un segundo automáticamente
    //         tasy::speaker_core extra_spk_core{};
    //         add_component<tasy::speaker_core>(ent_id, extra_spk_core);

    //         if (spk.flags & speaker::speaker_flags_three_dimensional) {

    //             tasy::speaker_spatial extra_spk_spatial{};
    //             add_component<speaker_spatial>(ent_id, extra_spk_spatial);
    //         }

    //         //Despues cargamos automaticamente el recurso
    //         load(spk, tasy::SOUND);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::speaker_core>) {

    //         add_component<tasy::speaker_core>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::speaker_spatial>) {

    //         add_component<tasy::speaker_spatial>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::bank>) {

    //         bank& bank(std::forward<Params>(p)...);
    //         add_component<tasy::bank>(ent_id, bank);

    //         //cargamos automaticamente el recurso
    //         load(bank, tasy::BANK);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::event>) {
    //         event& event(std::forward<Params>(p)...);
    //         add_component<tasy::event>(ent_id, event);
    //     }
    //     else if constexpr (std::is_same_v<T, tasy::listener>) {
    //         add_component<tasy::listener>(ent_id, std::forward<Params>(p)...);
    //     }
    //     else {
    //         static_assert(tasy::always_false_v<T>, "This overload of add_component is only meant to be used for the components of the engine.");
    //     }
    // }

    template <typename T>
    inline void engine::erase_component(tasy::entity ent_id)
    {
        (void)ent_id;
        // //BASE================================================================================================================================================================
        // if constexpr (std::is_same_v<T, tasy::position>) {
        //     erase_component<tasy::position>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::orientation>) {
        //     erase_component<tasy::orientation>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::scale>) {
        //     erase_component<tasy::scale>(ent_id);
        // }
        // //PHYSICS================================================================================================================================================================
        // else if constexpr (std::is_same_v<T, tasy::velocity>) {
        //     erase_component<tasy::velocity>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::acceleration>) {
        //     erase_component<tasy::acceleration>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::rigidbody_dynamic>) {
        //     physics_api::mark_to_destroy_physical_entity(engine_ecs_system, ent_id, physical_world);
        //     erase_component<tasy::rigidbody_dynamic>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::rigidbody_static>) {
        //     physics_api::mark_to_destroy_physical_entity(engine_ecs_system, ent_id, physical_world);
        //     erase_component<tasy::rigidbody_static>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::rigidbody_kinematic>) {
        //     physics_api::mark_to_destroy_physical_entity(engine_ecs_system, ent_id, physical_world);
        //     erase_component<tasy::rigidbody_kinematic>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::collider_box>) {
        //     physics_api::remove_collider_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::collider_box>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::collider_sphere>) {
        //     physics_api::remove_collider_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::collider_sphere>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::collider_capsule>) {
        //     physics_api::remove_collider_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::collider_capsule>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::sensor_box>) {
        //     physics_api::remove_sensor_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::sensor_box>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::sensor_sphere>) {
        //     physics_api::remove_sensor_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::sensor_sphere>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::sensor_capsule>) {
        //     physics_api::remove_sensor_shape(ent_id, engine_physics_engine);
        //     erase_component<tasy::sensor_capsule>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::physics_material>) {
        //     physics_api::remove_material(ent_id, engine_physics_engine);
        //     erase_component<tasy::physics_material>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::collision>) {
        //     erase_component<tasy::collision>(ecs::COLLISION_ID, ent_id);
        // }
        // //RENDERING================================================================================================================================================================
        // else if constexpr (std::is_same_v<T, tasy::node>) {
        //     engine_rendering_system.erase_node(engine_ecs_system, ent_id);
		// 	erase_component<tasy::node>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::camera>) {
        //     engine_rendering_system.erase_camera(engine_ecs_system, ent_id);
		// 	erase_component<tasy::camera>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::light>) {
        //     engine_rendering_system.erase_light(engine_ecs_system, ent_id);
		// 	erase_component<tasy::light>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::rendering_entity>) {
        //     engine_rendering_system.erase_rendering_entity(engine_ecs_system, ent_id);
		// 	erase_component<tasy::rendering_entity>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::world_image>) {
        //     engine_rendering_system.erase_world_image(engine_ecs_system, ent_id);
        //     erase_component<tasy::world_image>(ecs::WORLD_IMAGE, ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::particle_generator>) {
        //     engine_rendering_system.erase_particle_generator(engine_ecs_system, ent_id);
        //     erase_component<tasy::rendering_entity>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::image2d>) {
		// 	engine_rendering_system.erase_image(engine_ecs_system, ent_id);
		// 	erase_component<tasy::image2d>(ent_id);
        // }
        // else if constexpr (std::is_same_v<T, tasy::button>) {
		// 	erase_component<tasy::button>(ent_id);
        // }
        // else if constexpr (std::is_same_v < T, tasy::uitext>) {
        //     engine_rendering_system.erase_text(engine_ecs_system, ent_id);
        //     erase_component<tasy::uitext>(ent_id);
        // }
        // //AUDIO================================================================================================================================================================
        // else if constexpr (std::is_same_v<T, tasy::speaker>) {
        //     tasy::unimplemented_fail("");
        // }
        // else if constexpr (std::is_same_v<T, tasy::speaker_core>) {
        //     tasy::unimplemented_fail("");
        // }
        // else if constexpr (std::is_same_v<T, tasy::speaker_spatial>) {
        //     tasy::unimplemented_fail("");
        // }
        // else if constexpr (std::is_same_v<T, tasy::bank>) {
        //     tasy::unimplemented_fail("");
        // }
        // else if constexpr (std::is_same_v<T, tasy::event>) {
        //     tasy::unimplemented_fail("");
        // }
        // else if constexpr (std::is_same_v<T, tasy::listener>) {
        //     tasy::unimplemented_fail("");
        // }
        // //ERROR
        // else {
        //     static_assert(tasy::always_false_v<T>, "This overload of add_component is only meant to be used for the components of the engine.");
        // }
        tasy::unimplemented_fail(
            "unimplemented: migrating ecs methods"
        );
    }

    template <typename T>
    inline bool engine::erase_component_ok(tasy::entity ent_id) {
        (void)ent_id;
        tasy::unimplemented_fail(
            "unimplemented: migrating ecs methods"
        );
    }

    template <typename T>
    inline void engine::unregister_component() {
        engine_ecs_system.unregister_component<T>();
    }

    template <typename... Ts>
    inline view<Ts...> engine::iter() {
        return engine_ecs_system.iter<Ts...>();
    }
    template <typename... Ts>
    inline view<Ts...> engine::iter() const {
        return engine_ecs_system.iter<Ts...>();
    }
    template <typename... Ts>
    inline view_leading<Ts...> engine::iter_leading() {
        return engine_ecs_system.iter_leading<Ts...>();
    }
    template <typename... Ts>
    inline view_leading<Ts...> engine::iter_leading() const {
        return engine_ecs_system.iter_leading<Ts...>();
    }

#pragma endregion

    //RESOURCES
#pragma region Resources

    template<typename T>
    tasy::resource engine::add_resource(T&& resource) {
        return engine_ecs_system.add_resource(std::move(resource));
    }
    template<typename T>
    tasy::resource engine::add_resource(const T& resource) {
        return engine_ecs_system.add_resource(resource);
    }
    template<typename T, typename ...Args>
    tasy::resource engine::add_resource(Args&&... args) {
        return engine_ecs_system.add_resource(std::forward<Args>(args)...);
    }
    template <typename T>
    void engine::destroy_resource(tasy::resource res) {
        engine_ecs_system.destroy_resource<T>(res);
    }
    template <typename T>
    T& engine::find_resource(const resource resource_id) {
        return engine_ecs_system.find_resource<T>(resource_id);
    }
    template <typename T>
    const T& engine::find_resource(const resource resource_id) const {
        return engine_ecs_system.find_resource<T>(resource_id);
    }
    template <typename T>
    auto engine::find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>> {
        return engine_ecs_system.find_resource<T>(resource_id);
    }
    template <typename T>
    auto engine::find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>> {
        return engine_ecs_system.find_resource<T>(resource_id);
    }

#pragma endregion
    
    template <typename Speaker, typename SpeakerCore>
    inline auto engine::add_component_bundle_speaker(
        const tasy::entity entity, Speaker &&speaker, SpeakerCore &&core
    ) -> std::optional<std::reference_wrapper<tasy::speaker_spatial>> {
        load(speaker, tasy::SOUND);
        engine_ecs_system.add_component<tasy::speaker_core>(entity, core);
        engine_ecs_system.add_component<tasy::speaker>(entity, speaker);
        
        if (speaker.flags & speaker::speaker_flags_three_dimensional) {
            return std::ref(emplace_component<tasy::speaker_spatial>(
                entity, 
                std::numeric_limits<float>::signaling_NaN(),
                std::numeric_limits<float>::signaling_NaN()
            ));
        } else {
            return std::nullopt;
        }
    }
    template <typename Position, typename Orientation, typename Scale>
    inline auto engine::add_component_bundle_transform(const tasy::entity entity, Position &&position, Orientation &&orientation, Scale &&scale) -> void {
        emplace_component<tasy::position>(entity, std::forward<Position>(position));
        emplace_component<tasy::orientation>(entity, std::forward<Orientation>(orientation));
        emplace_component<tasy::scale>(entity, std::forward<Scale>(scale));
    }
}