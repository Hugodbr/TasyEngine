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

namespace tasy {
    struct world {
        template <typename ...Ts>
        struct view {
            using world_ref = std::conditional_t<
                std::conjunction_v<std::is_const<Ts>...>,
                const world&,
                world&
            >;
            world_ref w;
            std::tuple<std::pair<component_id, std::type_identity<Ts>>...> components;
            struct iterator {
                using storages_ref = std::tuple<
                    std::conditional_t<
                        std::is_const_v<Ts>,
                        std::reference_wrapper<const storage>,
                        std::reference_wrapper<storage>
                    >...
                >;
                using value_type = std::tuple<
                    const entity *,
                    std::conditional_t<
                        std::is_reference_v<Ts>,
                        std::reference_wrapper<std::remove_reference_t<Ts>>,
                        Ts
                    >...
                >;
                // XXX: NOT THREAD SAFE.
                storages_ref storages;
                // tasy::component_id leading_component;
                value_type current_value;

                value_type *operator->() const;
                value_type operator*() const;
                value_type operator[](std::ptrdiff_t) const;
                iterator& operator++();
                iterator operator++(int);
                iterator& operator--();
                iterator operator--(int);
                iterator& operator+=(std::ptrdiff_t);
                iterator& operator-=(std::ptrdiff_t);
                bool operator==(const iterator &other) const;
                bool operator!=(const iterator &other) const;
                auto operator<=>(const iterator &other) const {
                    return std::get<0>(current_value) <=> std::get<0>(other.current_value);
                }
                friend int operator-(const iterator &a, const iterator &b) {
                    (void)a;
                    (void)b;
                    // FIXME
                    // return std::get<0>(a.current_value).get().raw() - std::get<0>(b.current_value).get().raw();
                    tasy::unimplemented_fail(
                        "operator- for world::view::iterator is not implemented yet. This is required for the iterator to be a random access iterator."
                    );
                }
                friend iterator operator+(iterator it, std::ptrdiff_t offset) {
                    it += offset;
                    return it;
                }
                friend iterator operator-(iterator it, std::ptrdiff_t offset) {
                    it -= offset;
                    return it;
                }
                friend iterator operator+(std::ptrdiff_t offset, iterator it) {
                    it += offset;
                    return it;
                }
            };

            iterator begin();
            iterator end();
        };
        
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
        view<Ts...> iter_leading(Components ...pools);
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


    template <typename... Ts>
    inline world::view<Ts...>::iterator::value_type *world::view<Ts...>::iterator::operator->() const {
        return &current_value;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator::value_type world::view<Ts...>::iterator::operator*() const {
        return current_value;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator::value_type world::view<Ts...>::iterator::operator[](std::ptrdiff_t offset) const {
        return *std::next(*this, offset);
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator &world::view<Ts...>::iterator::operator++() {
        (*this) += 1;
        return *this;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator world::view<Ts...>::iterator::operator++(int) {
        const auto temp = *this;
        (*this) += 1;
        return temp;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator &world::view<Ts...>::iterator::operator--() {
        (*this) -= 1;
        return *this;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator world::view<Ts...>::iterator::operator--(int) {
        const auto temp = *this;
        (*this) -= 1;
        return temp;
    }

    namespace {
        // FIXME: este es el código más feo que he escrito en mi vida, refactorizarlo urgentemente. Pero hay iterador mágico chavales
        template <typename ...Ts, std::size_t ...Is>
        auto make_iterator_value_tuple(
            typename world::view<Ts...>::iterator::storages_ref storages,
            const entity *entity_id,
            std::index_sequence<Is...>
        ) -> std::optional<typename world::view<Ts...>::iterator::value_type> {
            const auto components = std::make_tuple(
                entity_id,
                (std::get<Is>(storages).get().template find_ok<std::remove_reference_t<Ts>>(*entity_id))...
            );
            if ((true && ... && std::get<Is + 1ull>(components).second)) {
                return std::make_optional(
                    std::make_tuple(
                        entity_id,
                        std::move(std::get<Is + 1ull>(components).first)...
                    )
                );
            } else {
                return std::nullopt;
            }
        }
        template <typename ...Ts, std::size_t ...Is>
        auto make_iterator_value_tuple_past_end(
            const entity *entity_id,
            std::index_sequence<Is...>
        ) {
            static std::tuple<
                std::remove_reference_t<Ts>...
            > dangling{};
            return std::make_tuple(
                std::move(entity_id),
                std::move(std::ref(std::get<Is>(dangling)))...
            );
        }

        template <typename... Ts, std::size_t... Is>
        auto make_iterator_storage_tuple(
            tasy::world::view<Ts...> &view,
            std::index_sequence<Is...>
        ) {
            return std::make_tuple(
                std::ref(view.w.storages.at(view.w.components.allocator.identifiers.at(
                    std::get<Is>(view.components).first.read_index()
                ).read_index()))...
            );
        }
    }

    template <typename... Ts>
    inline world::view<Ts...>::iterator &world::view<Ts...>::iterator::operator+=(std::ptrdiff_t offset) {
        const entity *const current = std::get<0>(current_value);
        const auto &leading_storage = std::get<0>(storages).get();
        const auto past_the_end = make_iterator_value_tuple_past_end<Ts...>(
            &leading_storage.components.get_dense_to_index_vector().back() + 1ull,
            std::index_sequence_for<Ts...>{}
        );
        
        const entity *next = current + offset;
        auto value = make_iterator_value_tuple<Ts...>(storages, next, std::index_sequence_for<Ts...>{});
        const std::ptrdiff_t direction = (offset > 0) ? 1 : -1;
        while (!value.has_value() && next != std::get<const entity*>(past_the_end)) {
            next += direction;
            value = make_iterator_value_tuple<Ts...>(storages, next, std::index_sequence_for<Ts...>{});
        }
        if (value.has_value()) {
            current_value = std::move(value.value());
        } else {
            current_value = past_the_end;
        }
        return *this;
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator &world::view<Ts...>::iterator::operator-=(std::ptrdiff_t offset) {
        const entity *const current = std::get<0>(current_value);
        const auto &leading_storage = std::get<0>(storages).get();
        const auto past_the_end = make_iterator_value_tuple_past_end<Ts...>(
            &leading_storage.components.get_dense_to_index_vector().front() - 1ull,
            std::index_sequence_for<Ts...>{}
        );
        
        const entity *previous = current - offset;
        auto value = make_iterator_value_tuple<Ts...>(storages, previous, std::index_sequence_for<Ts...>{});
        const std::ptrdiff_t direction = (offset > 0) ? -1 : 1;
        while (!value.has_value() && previous != std::get<const entity*>(past_the_end)) {
            previous += direction;
            value = make_iterator_value_tuple<Ts...>(storages, previous, std::index_sequence_for<Ts...>{});
        }
        if (value.has_value()) {
            current_value = std::move(value.value());
        } else {
            current_value = past_the_end;
        }
        return *this;
    }

    template <typename... Ts>
    inline bool world::view<Ts...>::iterator::operator==(const iterator &other) const {
        return std::get<0>(current_value) == std::get<0>(other.current_value);
    }
    template <typename... Ts>
    inline bool world::view<Ts...>::iterator::operator!=(const iterator &other) const {
        return std::get<0>(current_value) != std::get<0>(other.current_value);
    }

    template <typename... Ts>
    inline world::view<Ts...>::iterator world::view<Ts...>::begin() {
        const component_id leading_component = std::get<0>(components).first;
        auto &leading_storage = w.storages.at(w.components.allocator.identifiers.at(leading_component.read_index()).read_index());
        auto storages_tuple = make_iterator_storage_tuple<Ts...>(*this, std::index_sequence_for<Ts...>{});
        const entity *first_entity = &leading_storage.components.get_dense_to_index_vector().front();
        return iterator{
            storages_tuple,
            make_iterator_value_tuple<Ts...>(storages_tuple, first_entity, std::index_sequence_for<Ts...>{}).value()
        };
    }
    template <typename... Ts>
    inline world::view<Ts...>::iterator world::view<Ts...>::end() {
        const component_id leading_component = std::get<0>(components).first;
        auto &leading_storage = w.storages.at(w.components.allocator.identifiers.at(leading_component.read_index()).read_index());
        auto storages_tuple = make_iterator_storage_tuple<Ts...>(*this, std::index_sequence_for<Ts...>{});
        const entity *past_the_end_entity = &leading_storage.components.get_dense_to_index_vector().back() + 1ull;
        return iterator{
            storages_tuple,
            make_iterator_value_tuple_past_end<Ts...>(past_the_end_entity, std::index_sequence_for<Ts...>{})
        };
    }


    template <typename... Ts, typename... Components>
    inline world::view<Ts...> world::iter_leading(Components... pools) {
        auto &world = *this;
        return view<Ts...>{
            world,
            std::make_tuple(
                std::make_pair(
                    components.is_registered(pools).first.get(),
                    std::type_identity<Ts>{}
                )...
            )
        };
    }
}

#endif
