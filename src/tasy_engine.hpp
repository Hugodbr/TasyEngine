#pragma once
#include <tasy_audio.hpp>
#include <tasy_rendering_backend_ogre.hpp>
#include <tasy_world.hpp>

namespace tasy {

    struct Engine {
        void init();
        bool update();
        void cleanup();

        /**
         * Creates an entity and returns its id. 
         * The id is needed to add components, or erase it.
         * Return value: id of the new entity
         */
        tasy::entity create_entity();
        /**
         * Erases the entity with the given id
         * In doing so, all its components will be erased or invalidated
         */
        void erase_entity(tasy::entity);
        /**
         * Before being able to attach any component to an entity its nedeed to register that type of component
         * Several componentes may have the same underlying type. Different components are only differenced by its id
         * Return value: id of the new component type
         */
        tasy::component register_component();
        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If a component_value is given, the component will be initialized with that data, otherwise there is no guarantee that the info it holds its valid
         * Return value: a reference to the created component
         */
        template <typename T>
        T& add_component(tasy::entity ent_id, tasy::component cmp_id, T&& component_value={});
        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If a component_value is given, the component will be initialized with that data, otherwise there is no guarantee that the info it holds its valid
         * Return value: a reference to the created component
         */
        template <typename T>
        std::optional<T&> add_component_ok(tasy::entity ent_id, tasy::component cmp_id, const T& component_value);
                /**
         * Adds a component of cmp_id type to ent_id entity.
         * If a component_value is given, the component will be initialized with that data, otherwise there is no guarantee that the info it holds its valid
         * Return value: a reference to the created component
         */
        template <typename T>
        std::optional<T&> add_component_ok(tasy::entity ent_id, tasy::component cmp_id, T&& component_value={});
        /**
         * Adds a component of cmp_id type to ent_id entity.
         * If a component_value is given, the component will be initialized with that data, otherwise there is no guarantee that the info it holds its valid
         * Return value: a reference to the created component
         */
        template <typename T>
        T& add_component(tasy::entity ent_id, tasy::component cmp_id, const T& component_value);
        /**
         * Erases the component of cmp_id type of the ent_id entity
         * This will throw an exception if that's not possible
         */
        template <typename T>
        void erase_component(tasy::entity ent_id, tasy::component cmp_id);
        /**
         * Erases the component of cmp_id type of the ent_id entity
         * This will throw an exception if that's not possible
         * Return value: returns true if the component could be erased
         */
        template <typename T>
        bool erase_component_ok(tasy::entity ent_id, tasy::component cmp_id);
        /**
         * Use this function when cmp_id component type is no longer needed.
         * This method will throw an exception if there is still any entity with a component of this type attached
         * Trying to create a component of that cmp_id after this function will result in an error
         */
        void unregister_component(tasy::component cmp_id);

        private:
        tasy::rendering_backend_ogre engine_rendering;
        tasy::TasyAudio engine_audio;
        tasy::world engine_world;
        /**
         * This method is responsible for copying all info that has changed in the engine since the last frame to the rendering process
         * (Pass all the positions and orientations back to ogre)
         */
        void ecs_to_rendering_data_pass();
    };

    template <typename T>
    T& Engine::add_component(tasy::entity ent_id, tasy::component cmp_id, T&& component_value){
        return *engine_world.storages.at(cmp_id).components.insert(ent_id, component_value);
    }
    template <typename T>
    T& Engine::add_component(tasy::entity ent_id, tasy::component cmp_id, const T& component_value){
        return *engine_world.storages.at(cmp_id).components.insert(ent_id, component_value);
    }
    template <typename T>
    std::optional<T&> Engine::add_component_ok(tasy::entity ent_id, tasy::component cmp_id, T&& component_value){   
        auto insert_ok_return = *engine_world.storages.at(cmp_id).components.insert_ok(ent_id, component_value);
        return insert_ok_return.second ? *insert_ok_return.first : std::nullopt;
    }
    template <typename T>
    std::optional<T&> Engine::add_component_ok(tasy::entity ent_id, tasy::component cmp_id, const T& component_value){
        auto insert_ok_return = *engine_world.storages.at(cmp_id).components.insert_ok(ent_id, component_value);
        return insert_ok_return.second ? *insert_ok_return.first : std::nullopt;
    }
    template <typename T>
    void Engine::erase_component(tasy::entity ent_id, tasy::component cmp_id){
        engine_world.storages.at(cmp_id).components.erase(ent_id);
    }
    template <typename T>
    bool Engine::erase_component_ok(tasy::entity ent_id, tasy::component cmp_id){
        return engine_world.storages.at(cmp_id).components.erase_ok(ent_id);
    }
}