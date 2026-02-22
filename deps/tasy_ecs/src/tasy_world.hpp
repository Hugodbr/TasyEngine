#ifndef TASY_WORLD_HPP
#define TASY_WORLD_HPP

#include <tasy_sparse_set.hpp>
#include "tasy_registry.hpp"
#include "tasy_entity.hpp"
#include "tasy_component.hpp"
#include "tasy_storage.hpp"

namespace tasy {
    struct world {
        sparse_set<storage> storages{};
        registry<entity_id> entities{};
        registry<component_id> components{};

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
    };

    template <typename T>
    inline T &world::find(const component component_id, const entity entity_id) {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::find().");    
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::find().");

        // TODO: verification of runtime size of type and alignement. OR even RTTI check.
        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template find<T>(stored_entity.get().read_index());
    }
    template <typename T>
    inline const T &world::find(const component component_id, const entity entity_id) const {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::find().");    
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::find().");
        
        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template find<T>(stored_entity.get().read_index());
    }

    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) -> std::pair<std::reference_wrapper<T>, bool> {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::find_ok().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::find_ok().");

        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template find_ok<T>(stored_entity.get().read_index());
    }
    template <typename T>
    inline auto world::find_ok(const component component_id, const entity entity_id) const -> std::pair<std::reference_wrapper<const T>, bool> {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::find_ok().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::find_ok().");

        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template find_ok<T>(stored_entity.get().read_index());
    }

    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, T &&component) {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::insert().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::insert().");

        auto &storage = storages.at(stored_component.get().read_index());
        storage.template insert<T>(stored_entity.get().read_index(), std::forward<T>(component));
    }
    template <typename T>
    inline void world::insert(const component component_id, const entity entity_id, const T &component) {
        insert<T>(component_id, entity_id, T{component});
    }
    template <typename T, typename... Args>
    inline T &world::emplace(const component component_id, const entity entity_id, Args &&...args) {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::emplace().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::emplace().");

        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template emplace<T>(stored_entity.get().read_index(), std::forward<Args>(args)...);
    }

    template <typename T>
    inline void world::erase(const component component_id, const entity entity_id) {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::erase().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::erase().");

        auto &storage = storages.at(stored_component.get().read_index());
        storage.template erase<T>(stored_entity.get().read_index());
    }
    template <typename T>
    inline bool world::erase_ok(const component component_id, const entity entity_id) {
        const auto [stored_component, component_registered] = components.is_registered(component_id);
        const auto [stored_entity, entity_registered] = entities.is_registered(entity_id);
        tasy::debugbreak_fail_unless(component_registered, "error: component_id is not registered in call to world::erase_ok().");
        tasy::debugbreak_fail_unless(entity_registered, "error: entity_id is not registered in call to world::erase_ok().");

        auto &storage = storages.at(stored_component.get().read_index());
        return storage.template erase_ok<T>(stored_entity.get().read_index());
    }
}

#endif
