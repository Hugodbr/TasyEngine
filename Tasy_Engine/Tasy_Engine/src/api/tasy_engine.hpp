#pragma once
//#include <tasy_rendering_backend_ogre.hpp>
//#include <tasy_world.hpp>
#include "../input/tasy_input.hpp"
#include "../audio/tasy_audio.hpp"

#include <windows.h>

        
namespace tasy {
    struct engine {
        void init();
        bool update();
        void cleanup();
        
        //scene get_active_scene();

        /**
         * Creates an entity and returns its id. 
         * The id is needed to add components, or erase it.
         * Return value: id of the new entity
         */
        //tasy::entity create_entity();

        /**
         * Erases the entity with the given id
         * In doing so, all its components will be erased or invalidated
         */
        //void erase_entity(tasy::entity);

        /**
         * Before being able to attach any component to an entity its nedeed to register that type of component
         * Several componentes may have the same underlying type. Different components are only differenced by its id
         * Return value: id of the new component type
         */
        //tasy::component register_component();

        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If the entity did not have a component of that type, the component will be initialized with the data given in component_value.
         * Otherwise, the application will abort with a failure.
         */
        //template <typename T>
        //void add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value);

        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If the entity did not have a component of that type, the component will be initialized with the data given in component_value.
         * Return value: a boolean indicating whether a new component was created (true) or (false) if it did nothing
         */
        // template <typename T>
        // bool add_component_ok(tasy::component cmp_id, tasy::entity ent_id, const T& component_value);

                /**
         * Adds a component of cmp_id type to ent_id entity.
         * If the entity did not have a component of that type, the component will be initialized with the data given in component_value.
         * Return value: a boolean indicating whether a new component was created (true) or (false) if it did nothing
         */
        // template <typename T>
        // bool add_component_ok(tasy::component cmp_id, tasy::entity ent_id, T&& component_value);
        
        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If the entity did not have a component of that type, the component will be initialized with the data given in component_value.
         */
        //template <typename T>
        //void add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value);

        //template <typename T>
        //T &find_component(tasy::component cmp_id, tasy::entity ent_id);
        //template <typename T>
        //const T &find_component(tasy::component cmp_id, tasy::entity ent_id) const;
        //template <typename T>
        //auto find_component_ok(tasy::component cmp_id, tasy::entity ent_id) -> std::optional<std::reference_wrapper<T>>;
        //template <typename T>
        //auto find_component_ok(tasy::component cmp_id, tasy::entity ent_id) const -> std::optional<std::reference_wrapper<const T>>;

        /**
         * Erases the component of cmp_id type of the ent_id entity
         * This will abort the application with a failure if the entity did not have a component of that type
         */
        //template <typename T>
        //void erase_component(tasy::component cmp_id, tasy::entity ent_id);
        /**
         * Erases the component of cmp_id type of the ent_id entity
         * Return value: returns true if the component was present and erased
         */
        //template <typename T>
        //bool erase_component_ok(tasy::component cmp_id, tasy::entity ent_id);
        /**
         * Use this function when cmp_id component type is no longer needed.
         * This method will throw an exception if there is still any entity with a component of this type attached
         * Trying to create a component of that cmp_id after this function will result in an error
         */
        //void unregister_component(tasy::component cmp_id);
        /**
         * Creates a new scene on the engine, only visible objects are assigned to a scene.
         * Scenes are treated like a stack. The one active is the upper one, and the only operations possible are push or pop to the top of the scene stack
         * Return value: the scene identifier
         */
        //scene create_and_push_scene();
        /**
         * Pops the current scene from the scene stack, the scene directly under this scene on the stack will become the active scene
         * If at the end of a frame the number of scenes on the stack is zero the game will close
         */
        //scene pop_scene();

        //void demand_exit();

        // FIXME: default initialization!
        //tasy::rendering_backend_ogre engine_rendering;
        //tasy::TasyAudio engine_audio;
        //tasy::world engine_world;
        //tasy::input engine_input;

        // Identifier for the `tasy::node` component.
        //tasy::component node_component_id;
        
    private:
        /**If this variable is false tasy::engine::update will return false, and in doing so the main loop will break, exiting the application*/
        /*
        bool game_should_continue = true;
        HMODULE game_plugin;
        typedef void game_function(void);
        game_function* init_game=nullptr;
        game_function* update_game=nullptr;
        game_function* end_game=nullptr;
        game_function* fixed_update_game=nullptr;
        */

        /**
         * This method is responsible for copying all info that has changed in the engine since the last frame to the rendering process
         * (Pass all the positions and orientations back to ogre)
         */
        //void ecs_to_rendering_data_pass();
    };

    /*
    template <typename T>
    void engine::add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value){
        engine_world.insert(cmp_id, ent_id, std::move(component_value));
    }
    template <typename T>
    void engine::add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value){
        engine_world.insert(cmp_id, ent_id, component_value);
    }
    
    template <typename T>
    inline T &engine::find_component(tasy::component cmp_id, tasy::entity ent_id) {
        return engine_world.find<T>(cmp_id, ent_id);
    }
    template <typename T>
    inline const T &engine::find_component(tasy::component cmp_id, tasy::entity ent_id) const {
        return engine_world.find<T>(cmp_id, ent_id);
    }
    template <typename T>
    inline auto engine::find_component_ok(tasy::component cmp_id, tasy::entity ent_id) -> std::optional<std::reference_wrapper<T>> {
        return engine_world.find_ok<T>(cmp_id, ent_id);
    }
    template <typename T>
    inline auto engine::find_component_ok(tasy::component cmp_id, tasy::entity ent_id) const -> std::optional<std::reference_wrapper<const T>> {
        return engine_world.find_ok<T>(cmp_id, ent_id);
    }

    // XXX: Removed because it encourages uncertainty to the caller and it is not efficient to implement.
    // Call find_ok() before add_component() if you want to know if the component was already present or not.
    // template <typename T>
    // bool Engine::add_component_ok(tasy::component cmp_id, tasy::entity ent_id, T&& component_value){
    //     auto insert_ok_return = *engine_world.storages.at(cmp_id).insert_ok(ent_id, component_value);
    //     return insert_ok_return.second ? *insert_ok_return.first : std::nullopt;
    // }
    // }
    // template <typename T>
    // bool Engine::add_component_ok(tasy::entity ent_id, tasy::component cmp_id, const T& component_value){
    //     auto insert_ok_return = *engine_world.storages.at(cmp_id).insert_ok(ent_id, component_value);
    //     return insert_ok_return.second ? *insert_ok_return.first : std::nullopt;
    // }

    template <typename T>
    void engine::erase_component(tasy::component cmp_id, tasy::entity ent_id){
        engine_world.erase<T>(cmp_id, ent_id);
    }
    template <typename T>
    bool engine::erase_component_ok(tasy::component cmp_id, tasy::entity ent_id){
        return engine_world.erase_ok<T>(cmp_id, ent_id);
    }
    */
}