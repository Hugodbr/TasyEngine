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
#include "tasy_storage.hpp"
#include "world/tasy_view_leading.hpp"

namespace tasy {
    struct world {
        sparse_set<storage> storages{};
        registry<entity_id> entities{};
        registry<component_id> components{};
        // TODO: reources: std::unordered_map<resource_id, resource> where resource: std::any

        entity allocate_entity();
        void register_entity(const entity id);
        void unregister_entity(const entity id);
        void free_entity(const entity id);

        component allocate_component();
        void register_component(const component id);
        void unregister_component(const component id);
        void free_component(const component id);


        template <typename T>
        T &find(const component component_id, const entity entity_id);
        template <typename T>
        const T &find(const component component_id, const entity entity_id) const;

        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::pair<std::reference_wrapper<T>, bool>;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::pair<std::reference_wrapper<const T>, bool>;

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

        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
    };

    template <typename T>
    inline T &world::find(const component component_id, const entity entity_id) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);
        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        auto &storage = storages.at(stored_component.read_index());
        return storage.template find<T>(stored_entity.read_index());
    }
    template <typename T>
    inline const T &world::find(const component component_id, const entity entity_id) const {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);
        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        
        auto &storage = storages.at(stored_component.read_index());
        return storage.template find<T>(stored_entity.read_index());
    }

    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) -> std::pair<std::reference_wrapper<T>, bool> {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);
        // TODO: verification of runtime size of type and alignement. OR even RTTI check.

        auto &storage = storages.at(stored_component.read_index());
        return storage.template find_ok<T>(stored_entity.read_index());
    }
    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) const -> std::pair<std::reference_wrapper<const T>, bool> {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);

        auto &storage = storages.at(stored_component.read_index());
        return storage.template find_ok<T>(stored_entity.read_index());
    }

    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, T &&component) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);

        auto &storage = storages.at(stored_component.read_index());
        storage.template insert<T>(stored_entity.read_index(), std::forward<T>(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        insert<T>(component_id, entity_id, T{component});
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);

        auto &storage = storages.at(stored_component.read_index());
        return storage.template emplace<T>(stored_entity.read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline void world::erase(const component component_id, const entity entity_id) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);

        auto &storage = storages.at(stored_component.read_index());
        storage.template erase<T>(stored_entity.read_index());
    }
    template <typename T>
    inline bool world::erase_ok(const component component_id, const entity entity_id) {
        const auto stored_component = components.get_identifier_registered_expect(component_id);
        const auto stored_entity = entities.get_identifier_registered_expect(entity_id);

        auto &storage = storages.at(stored_component.read_index());
        return storage.template erase_ok<T>(stored_entity.read_index());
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
                    storages.at(components.get_identifier_registered_expect(pools).read_index())
                )...
            )
        };
    }

}

#endif
