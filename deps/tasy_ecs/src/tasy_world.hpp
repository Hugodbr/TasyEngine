#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <type_traits>
#include <tuple>
#include <functional>
#include <optional>
#include <tasy_sparse_set.hpp>
#include "tasy_registry.hpp"
#include "tasy_entity.hpp"
#include "tasy_component.hpp"
#include "tasy_resource.hpp"
#include "world/tasy_storage.hpp"
#include "world/tasy_view_leading.hpp"
#include "world/tasy_view.hpp"

namespace tasy {
    struct world {
        sparse_set<storage> storages{};
        resource_storage resource_store{};

        registry<entity_id> entities{};
        registry<component_id> components{};
        registry<resource_id> resources{};

        entity allocate_entity();
        void register_entity(const entity id);
        void unregister_entity(const entity id);
        void free_entity(const entity id);

        component allocate_component();
        void register_component(const component id);
        void unregister_component(const component id);
        void free_component(const component id);

        resource allocate_resource();
        // static_assert(false, "// FIXME: separate register resource into registration and insertion");
        template <typename T>
        void register_resource(const resource id, T &&res);
        template <typename T>
        void register_resource(const resource id, const T &res);
        template <typename T, typename... Args>
        T &register_resource(const resource id, Args &&...args);
        void unregister_resource(const resource id);
        void free_resource(const resource id);


        template <typename T>
        T &find(const component component_id, const entity entity_id);
        template <typename T>
        const T &find(const component component_id, const entity entity_id) const;

        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;

        template <typename T>
        void insert(const component component_id, const entity entity_id, T &&component);
        template <typename T>
        void insert(const component component_id, const entity entity_id, const T &component);
        template <typename T, typename... Args>
        T &emplace(const component component_id, const entity entity_id, Args &&...args);

        template <typename T>
        void erase(const component component_id, const entity entity_id);
        template <typename T>
        bool erase_ok(const component component_id, const entity entity_id);
        

        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        template <typename T>
        storage &find_storage(const component component_id);
        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        template <typename T>
        const storage &find_storage(const component component_id) const;


        template <typename T>
        T &find_resource(const resource resource_id);
        template <typename T>
        const T &find_resource(const resource resource_id) const;
        template <typename T>
        auto find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>>;

        tasy::entity_id get_registered_entity(const entity id) const;
        tasy::component_id get_registered_component(const component id) const;
        tasy::resource_id get_registered_resource(const resource id) const;

        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);
    };

    template <typename T>
    inline void world::register_resource(const resource id, T &&res) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        resource_store.insert<T>(stored.read_index(), std::move(res));
    }
    template <typename T>
    inline void world::register_resource(const resource id, const T &res) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        resource_store.insert<T>(stored.read_index(), res);
    }
    template <typename T, typename... Args>
    inline T &world::register_resource(const resource id, Args &&...args) {
        resources.register_identifier(id);
        const auto stored = get_registered_resource(id);
        return resource_store.emplace<T>(stored.read_index(), std::forward<Args>(args)...);
    }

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
        const auto stored_entity = get_registered_entity(entity_id);
        auto &storage = find_storage<T>(component_id);
        storage.template insert<T>(stored_entity.read_index(), std::move(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        insert<T>(component_id, entity_id, T{component});
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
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
}

#endif
