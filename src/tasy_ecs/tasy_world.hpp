#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <type_traits>
#include <tuple>
#include <functional>
#include <optional>
#include <tasy_sparse_set.hpp>
#include <tasy_type_traits.hpp>
#include <tasy_registry.hpp>
#include "tasy_entity.hpp"
#include "tasy_component.hpp"
#include "tasy_resource.hpp"
#include "world/tasy_storage.hpp"
#include "world/tasy_view_leading.hpp"
#include "world/tasy_view.hpp"

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * NOTE: tasy_engine has an additional abstraction layer -- please consult the comments in tasy_engine.hpp.
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * HOW TO USE:
 * Entity usage cycle:
    * int id = allocate_entity();
    * register_entity(id);
    * id = get_registered_entity(id).raw();
        * // Use the stored entity to add components
    * unregister_entity(id); // DELETES THE ENTITY
    * free_entity(id);
 * 
 * Component usage cycle:
    * // Perform the following two steps once per component type.
    * int velocity_id = allocate_component();
    * register_component(velocity_id);
    * velocity_id = get_registered_component(velocity_id).raw();
        * // Add the component to a specific entity
        * insert<velocity_type>(velocity_id, entity_id, velocity_type{0,0,1}); 
            * //o emplace<velocity_type>(velocity_id, entity_id, 0, 0, 1)
        * velocity_type& vel = find<velocity_type>(velocity_id, entity_id);
        * erase<velocity_type>(velocity_id,entity_id);
    * unregister_component(velocity_id);
    * free_component(velocity_id);
 * 
 * Resource usage cycle:
    * int resource_id = allocate_resource();
    * register_resource(resource_id);
    * resource_id = get_registered_resource(resource_id);
        * // Operate on the resource
        * insert_resource<resource_type>(resource_id, resource_type{arg1,arg2});
        * // o emplace_resource<resource_type>(resource_id,resource_type(arg1,arg2));
        * resource_type& t = find_resource<resource_type>(resource_id)
    * unregister_resource(resource_id);
    * free_resource(resource_id);
 * 
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
    enum struct entity_valid_result : std::uint8_t {
        valid = 0,
        invalid_unregistered,
        invalid_mismatched
    };

    struct world {
        /**
         * Contains one element in the sparse set for each component that has been registered
         * storage is a type that contains a sparse set. So this is efectively a sparse set of sparse sets
         * In the first level sparse set we choose the type of component.
         * On the second level we choose the entity whose component (of the type selected on the first level) data we want to access
         * So this can be accessed as "component_typeB_of_entityA = storages.find(component_id_B).components.find(entity_id_A)"
         */
        sparse_set<storage> storages{};

        /**
         * Unordered map that stores the resources of the game.
         * this is a unordered_map<resource_id, any>
         * any, as the name implies, can be any type. This means that any type of information may be stored.
         */
        resource_storage resource_store{};

        /**
         * Entity registry. Entities must be registered to be active and accessible.
         * When an unit becomes inactive, it must be unregistered.
         * When registering a unit, the returned identifier is only valid for the current registry.
         */
        registry<entity_id> entities{};
        /**
         * Component registry. Serializable structs may be registered to retrieve an identifier.
         * This identifier allows its respective component to be added to entities.
         */
        registry<component_id> components{};
        /**
         * Resource registry. Resources must be registered to be accessible.
         * When registering a resource, the returned identifier allows it to be accessed.
         */
        registry<resource_id> resources{};

        TASY_MODULE_API void destroy_storages_raw();
        TASY_MODULE_API void destroy_raw();

        /**
         * Returns a new unique identifier for an entity.
         */
        TASY_MODULE_API entity allocate_entity();
        /**
         * Uses a unique identifier previously created with tasy::world::allocate_entity() to register an entity, allowing its data to be accessed and modified.
         */
        TASY_MODULE_API void register_entity(const entity id);
        /**
         * Removes an entity from the registry, invalidating its identifier. 
         * The identifier will remain invalid and unusable until free_entity() is called, freeing it up for allocation.
         */
        TASY_MODULE_API void unregister_entity(const entity id);
        /**
         * Frees up a previously deleted entity's identifier to allocate it in the future.
         * If not called, unexpected behaviour may arise.
         */
        TASY_MODULE_API void free_entity(const entity id);

        TASY_MODULE_API entity_valid_result is_entity_valid(const entity id) const;

        /**
         * Returns a new unique identifier for a component.
         */
        TASY_MODULE_API component allocate_component();

        TASY_MODULE_API void register_component_sized(const component id, const std::size_t component_size);
        /**
         * Registers a component type, allowing it to be used and assigned to units. Requires a unique identifier previously created with allocate_component().
         * Each component type need only be registered once. Further instances of the same component will already be registered under the same identifier.
         * In the case that the same component type is registered under multiple identifiers, each identifier will be assigned its own component pool.
         * This means that each pool can be iterated over separately.
         */
        TASY_MODULE_API void register_component(const component id);
        /**
         * Removes a component from the registry, detaching it from all entities and preventing further usage.
         * The identifier will remain invalid and unusable until free_component() is called, freeing it up for allocation.
         */
        TASY_MODULE_API void unregister_component(const component id);
        /**
         * Frees up a previously deleted component's identifier to allocate it in the future.
         */
        TASY_MODULE_API void free_component(const component id);

        /**
         * Returns a new unique identifier for a resource.
         */
        TASY_MODULE_API resource allocate_resource();
        /**
         * Registers a specific resource, allowing it to be accessed and modified. Requires a unique identifier previously created with allocate_resource(). Resource type must be specified.
         */
        template <typename T>
        void register_resource(const resource id, T &&res);
        template <typename T, typename... Args>
        T &register_resource(const resource id, Args &&...args);
        /**
         * Removes a resource from the registry, preventing further access.
         * The identifier will remain invalid and unusable until free_resource() is called, freeing it up for allocation.
         */
        TASY_MODULE_API void unregister_resource(const resource id);
        /**
         * Frees up a previously deleted resource's identifier to allocate it in the future.
         */
        TASY_MODULE_API void free_resource(const resource id);

        /**
         * Retrieves a reference to a specific component attached to a specific unit, using their identifiers. Component type must be specified.
         * Will throw an exception if the component type or the entity do not exist or the component could not be found in the entity.
         * Example:
            * find<tasy::position>(position_id, player_entity_id)
         */
        template <typename T>
        T &find(const component component_id, const entity entity_id);
        /**
         * Retrieves a constant reference to a specific component attached to a specific unit, using their identifiers. Component type must be specified.
         * Will throw an exception if the component type or the entity do not exist or the component could not be found in the entity.
         * Example:
            * find<tasy::position>(position_id, player_entity_id)
         */
        template <typename T>
        const T &find(const component component_id, const entity entity_id) const;

        /**
         * Retrieves a reference to a specific component attached to a specific unit, using their identifiers. Component type must be specified.
         * Will return std::nullopt_t if the component type or the entity do not exist or the component could not be found in the entity.
         * Example:
            * auto find_result = find_ok<tasy::position>(position_id, player_entity_id)
            * if(find_result) { Do things with component }
            * else { component could not be found }
         */
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        /**
         * Retrieves a constant reference to a specific component attached to a specific unit, using their identifiers. Component type must be specified.
         * Will return std::nullopt_t if the component type or the entity do not exist or the component could not be found in the entity.
         * Example:
            * auto find_result = find_ok<tasy::position>(position_id, player_entity_id)
            * if(find_result) { Do things with component }
            * else { component could not be found }
         */
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;

        /**
         * Attaches a struct to an entity as a component of the specified type, using their identifiers. Component type must be specified.
         * Will throw an exception if the component type or the entity do not exist or the component was already attached to the entity.
         * Example:
            * insert(position_id, player_entity_id, position{ vec3{x,y,z}});
         */
        template <typename T>
        void insert(const component component_id, const entity entity_id, T &&component);
        template <typename T>
        void insert(const component component_id, const entity entity_id, const T &component);
        /**
         * Uses the provided parameters to create a struct matching the component's type and attaches it to the specified entity, using their identifiers. Component type must be specified.
         * Will throw an exception if the component type or the entity do not exist or the parameters do not match a valid constructor for the component.
         * Example:
            * emplace<position>(position_id, player_entity_id, x_pos,y_pos,z_pos)
         */
        template <typename T, typename... Args>
        T &emplace(const component component_id, const entity entity_id, Args &&...args);

        /**
         * Removes the specified component from a unit, using their identifiers. Component type must be specified.
         * Will throw an exception if the component type or the entity do not exist or the component could not be found in the entity.
         */
        template <typename T>
        void erase(const component component_id, const entity entity_id);
        /**
         * Removes the specified component from a unit, using their identifiers. Component type must be specified.
         * Returns whether the component was successfully removed or not (i.e. if the component type or the entity do not exist or the component could not be found in the entity).
         */
        template <typename T>
        bool erase_ok(const component component_id, const entity entity_id);
        

        /**
         * Retrieves a sparse set containing all components of the specified type, using its identifier.
         */
        template <typename T>
        storage &find_storage(const component component_id);
        /**
         * Retrieves a sparse set containing all components of the specified type, using its identifier.
         */
        template <typename T>
        const storage &find_storage(const component component_id) const;

        
        /**
         * Retrieves a reference to a resource, using its identifier. Resource type must be specified.
         * Will throw an exception if the resource was not registered or could not be found.
         * Example:
            * find_resource<points>(points_resoruce_id)
        */
        template <typename T>
        T &find_resource(const resource resource_id);
        /**
         * Retrieves a constant reference to a resource, using its identifier. Resource type must be specified.
         * Will throw an exception if the resource was not registered or could not be found.
         * Example:
            * find_resource<points>(points_resoruce_id)
        */
        template <typename T>
        const T &find_resource(const resource resource_id) const;
        /**
         * Retrieves a reference to a resource, using its identifier. Resource type must be specified.
         * Will return std::nullopt_t if the resource was not registered or could not be found.
         * Example:
            * auto find_return_value = find_resource_ok<points>(points_resource_id);
            * if(find_return_value) { do things with resource}
            * else { resource could not be found}
        */
        template <typename T>
        auto find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        /**
         * Retrieves a constant reference to a resource, using its identifier. Resource type must be specified.
         * Will return std::nullopt_t if the resource was not registered or could not be found.
         * Example:
            * auto find_return_value = find_resource_ok<points>(points_resource_id);
            * if(find_return_value) { do things with resource}
            * else { resource could not be found}
        */
        template <typename T>
        auto find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;
        /**
        * Checks whether a component type is attached to an entity, using their identifiers.
        */
        TASY_MODULE_API bool has_component(const component, const entity) const;
        /**
        * Retrieves the number of unique component types that have been registered.
        */
        TASY_MODULE_API size_t get_number_of_components() const;
        /**
         * Retrieves the updated identifier for an entity.
         * This should be called after registering or modifying an entity to update the identifier provided by allocate methods.
         * Due to how identifiers work, flags may change after edits, which can possibly cause a mismatch.
         */
        TASY_MODULE_API tasy::entity_id get_registered_entity(const entity id) const;
        /**
         * Retrieves the updated identifier for a component.
         * This should be called after registering or modifying a component to update the identifier provided by allocate methods.
         * Due to how identifiers work, flags may change after edits, which can possibly cause a mismatch.
         */
        TASY_MODULE_API tasy::component_id get_registered_component(const component id) const;
        /**
         * Retrieves the updated identifier for a resource.
         * This should be called after registering or modifying a resource to update the identifier provided by allocate methods.
         * Due to how identifiers work, flags may change after edits, which can possibly cause a mismatch.
         */
        TASY_MODULE_API tasy::resource_id get_registered_resource(const resource id) const;

        /**
         * Iterates over every entity that contains all specified components.
         * This method assumes that the first component provided has the smallest registry amongst them. If registry size is not known, consider using iter() to enhance performance.
         * Example:
            * // Since we know that there are fewer velocity components than position components, we use iter_leading()
            * auto view_leading = world.iter_leading<velocity &, position &>(component_velocity, component_position);
            * for (auto [entity, vel, pos] : view_leading) {
            *   // entity contains the current iterated entity's identifier
            *   // vel contains a reference to the current iterated velocity component
            *   // pos contains a reference to the current iterated position component
            * }
         */
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools) const;
        /**
         * Iterates over every entity that contains all specified components.
         * This method searches for the smallest registry amongst all provided components. If this is known, consider using iter_leading() to enhance performance.
         * Example:
            * // Since we don't know if there are more position components or velocity components (for the sake of the hypothetical), we use iter().
            * auto view = world.iter<position &, velocity &>(component_position, component_velocity);
            * for (auto [entity, pos, vel] : view) {
            *   // entity contains the current iterated entity's identifier
            *   // pos contains a reference to the current iterated position component
            *   // vel contains a reference to the current iterated velocity component
            * }
         */
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools) const;
    };

    template <typename T>
    inline T &world::find(const component component_id, const entity entity_id)
    {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template find<T>(stored_entity.read_index());
    }
    template <typename T>
    inline const T &world::find(const component component_id, const entity entity_id) const {
        const auto stored_entity = get_registered_entity(entity_id);
        const auto &storage = find_storage<T>(component_id);
        return storage.template find<T>(stored_entity.read_index());
    }

    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>> {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template find_ok<T>(stored_entity.read_index());
    }
    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) const ->
        std::optional<std::reference_wrapper<const T>> {
        const auto stored_entity = get_registered_entity(entity_id);

        const auto &storage = find_storage<T>(component_id);
        return storage.template find_ok<T>(stored_entity.read_index());
    }

    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, T &&component) {
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template insert<T>(stored_entity.read_index(), std::move(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template insert<T>(stored_entity.read_index(), component);
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
        static_assert(
           std::is_trivially_default_constructible_v<T>,
           "static error: component type must be trivially default constructible"
        );
        static_assert(
           std::is_trivially_copyable_v<T>,
           "static error: component type must be trivially copyable"
        );
        static_assert(
            std::is_trivially_destructible_v<T>,
            "static error: component type must be trivially destructible"
        );
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template emplace<T>(stored_entity.read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline void world::erase(const component component_id, const entity entity_id) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template erase<T>(stored_entity.read_index());
    }
    template <typename T>
    inline bool world::erase_ok(const component component_id, const entity entity_id) {
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        return storage.template erase_ok<T>(stored_entity.read_index());
    }

    template <typename T>
    inline storage &world::find_storage(const component component_id) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        return storages.at(stored_component.read_index());
    }
    template <typename T>
    inline const storage &world::find_storage(const component component_id) const {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        return storages.at(stored_component.read_index());
    }

    template <typename T>
    inline void world::register_resource(const resource id, T &&res)
    {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        resource_store.insert<T>(stored.read_index(), std::forward<T>(res));
    }
    template <typename T, typename... Args>
    inline T &world::register_resource(const resource id, Args &&...args) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        return resource_store.emplace<T>(stored.read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline T &world::find_resource(const resource resource_id) {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find<T>(stored_resource.read_index());
    }
    template <typename T>
    inline const T &world::find_resource(const resource resource_id) const {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find<T>(stored_resource.read_index());
    }
    template <typename T>
    inline auto world::find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>> {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find_ok<T>(stored_resource.read_index());
    }
    template <typename T>
    inline auto world::find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>> {
        const auto stored_resource = get_registered_resource(resource_id);
        return resource_store.find_ok<T>(stored_resource.read_index());
    }

    template <typename ...Ts, typename ...Components>
    inline view_leading<Ts...> world::iter_leading(Components ...pools) {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter_leading() expects component identifiers as arguments"
        );
        return view_leading<Ts...>{
            std::make_tuple(
                std::ref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
    template <typename ...Ts, typename ...Components>
    inline view_leading<Ts...> world::iter_leading(Components ...pools) const {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter_leading() expects component identifiers as arguments"
        );
        return view_leading<Ts...>{
            std::make_tuple(
                std::cref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
    template <typename... Ts, typename... Components>
    inline view<Ts...> world::iter(Components... pools) {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter() expects component identifiers as arguments"
        );
        return view<Ts...>{
            std::make_tuple(
                std::ref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }

    template <typename... Ts, typename... Components>
    inline view<Ts...> world::iter(Components... pools) const {
        static_assert(
            std::conjunction_v<std::is_same<Components, component>...>,
            "error: iter() expects component identifiers as arguments"
        );
        return view<Ts...>{
            std::make_tuple(
                std::cref<typename std::pair<storage, Ts>::first_type>(
                    find_storage<Ts>(pools)
                )...
            )
        };
    }
}

#endif
