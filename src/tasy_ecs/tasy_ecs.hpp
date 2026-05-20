#pragma once

#include "tasy_world.hpp"
#include <typeinfo>
#include <typeindex>
#include <unordered_map>
#include <memory>
#include <type_traits>

namespace tasy {
	struct ecs {
        // The world, but it's a JOJO reference https://www.youtube.com/watch?v=NRBqnKjJ8AE
        tasy::world zawarudo{};
        std::unordered_map<std::type_index, component> component_from_type{};
        std::unordered_map<std::type_index, resource> resource_from_type{};

        void destroy_raw();
        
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
        T& find_resource();
        template <typename T>
        const T& find_resource() const;
        template <typename T>
        auto find_resource_ok() -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_resource_ok() const -> std::optional<std::reference_wrapper<const T>>;


        template <typename T>
        void destroy_resource(tasy::resource);
        template <typename T>
        void destroy_resource();

        template <typename T>
        tasy::component register_component();
        template <typename T>
		void unregister_component();
        
        template <typename T>
        tasy::component get_component() const;
        template <typename T>
        auto get_component_ok() const -> std::optional<tasy::component>;

		template<typename T>
		void add_component(tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        T &emplace_component(tasy::entity ent_id, Params&&...p);
        template<typename T>
        void set_component(tasy::entity ent_id, T component_value);

        //ENTITIES
        tasy::entity create_entity();
        void erase_entity(tasy::entity ent);
		//void erase_all_entity_components(tasy::entity ent);

        // BUG: this allows only for components in the tasy::ecs::cmp_id enum to be queried, disallowing user-components
        template <typename ...Ts>
        view_leading<Ts...> iter_leading();
        template <typename ...Ts>
        view_leading<Ts...> iter_leading() const;
        // BUG: this allows only for components in the tasy::ecs::cmp_id enum to be queried, disallowing user-components
        template <typename ...Ts>
        view<Ts...> iter();
        template <typename ...Ts>
        view<Ts...> iter() const;
        
        template <typename T>
        T& find(const entity entity_id);
        template <typename T>
        const T& find(const entity entity_id) const;
        template <typename T>
        auto find_ok(const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;
        
        template <typename T>
        bool has_component(const entity entity_id) const;
        
        template <typename T>
        void erase(const entity entity_id);
        template <typename T>
        bool erase_ok(const entity entity_id);
	};

    template <typename T>
    inline tasy::component ecs::register_component() {
		tasy::component new_component = zawarudo.allocate_component();
        const auto insertion = component_from_type.insert({std::type_index{typeid(T)}, new_component});
        tasy::debugbreak_fail_unless(insertion.second, "error: component type already registered in call to register_component<T>()");

        static constexpr std::size_t component_size{
            std::is_empty_v<T> ? 0ul : sizeof(T)
        };
		zawarudo.register_component_sized(new_component, component_size);
		return zawarudo.get_registered_component(new_component).raw();
    }
    template <typename T>
    inline void ecs::unregister_component() {
        const auto it = component_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != component_from_type.end(), "error: component type not registered in call to unregister_component<T>()");
        const tasy::component cmp_id = it->second;
        component_from_type.erase(it);
        zawarudo.unregister_component(cmp_id);
        zawarudo.free_component(cmp_id);
    }

    template <typename T>
    inline tasy::component ecs::get_component() const {
        const auto it = component_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != component_from_type.end(), "error: component type not registered in call to get_component<T>()");
        return it->second;
    }
    template <typename T>
    inline auto ecs::get_component_ok() const -> std::optional<tasy::component> {
        const auto it = component_from_type.find(std::type_index{typeid(T)});
        if (it == component_from_type.end()) {
            return std::nullopt;
        }
        return it->second;
    }

    template <typename T>
    inline void ecs::add_component(tasy::entity ent_id, T &&component_value)
    {
		zawarudo.insert<T>(get_component<T>(), ent_id, std::move(component_value));
    }
    template<typename T>
    inline void ecs::add_component(tasy::entity ent_id, const T& component_value)
    {
		zawarudo.insert<T>(get_component<T>(), ent_id, component_value);
    }
    template<typename T, typename ...Params>
    inline T &ecs::emplace_component(tasy::entity ent_id, Params&& ...p)
    {
		return zawarudo.emplace<T>(get_component<T>(), ent_id, std::forward<Params>(p)...);
    }

    template<typename T>
    inline void ecs::set_component(tasy::entity ent_id, T component_value) {
        if (has_component<T>(ent_id)) {
            find<T>(ent_id) = std::move(component_value);
        }
        else {
            emplace_component<T>(ent_id, std::move(component_value));
        }
    }

    template<typename ...Ts>
    inline view_leading<Ts...> ecs::iter_leading()
    {
        return zawarudo.iter_leading<Ts...>(get_component<Ts>()...);
    }
    template <typename... Ts>
    inline view_leading<Ts...> ecs::iter_leading() const
    {
        return zawarudo.iter_leading<Ts...>(get_component<Ts>()...);
    }
    template <typename... Ts>
    inline view<Ts...> ecs::iter()
    {
        return zawarudo.iter<Ts...>(get_component<Ts>()...);
    }
        template <typename... Ts>
    inline view<Ts...> ecs::iter() const
    {
        return zawarudo.iter<Ts...>(get_component<Ts>()...);
    }

    template<typename T>
    inline T& ecs::find(const entity entity_id)
    {
		return zawarudo.find<T>(get_component<T>(), entity_id);
    }
    template<typename T>
    inline const T& ecs::find(const entity entity_id) const
    {
		return zawarudo.find<T>(get_component<T>(), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const entity entity_id) -> std::optional<std::reference_wrapper<T>>
    {
		return zawarudo.find_ok<T>(get_component<T>(), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>
    {
		return zawarudo.find_ok<T>(get_component<T>(), entity_id);
    }

    template <typename T>
    inline bool ecs::has_component(const entity entity_id) const {
        return zawarudo.has_component(get_component<T>(), entity_id);
    }

    template <typename T>
    void ecs::erase(const entity entity_id) {
        zawarudo.erase<T>(get_component<T>(), entity_id);
    }
    template <typename T>
    bool ecs::erase_ok(const entity entity_id) {
        return zawarudo.erase_ok<T>(get_component<T>(), entity_id);
    }

    template <typename T>
    tasy::resource ecs::add_resource(T &&resource) {
        const tasy::resource new_resource = zawarudo.allocate_resource();
        const auto insertion = resource_from_type.insert({std::type_index{typeid(T)}, new_resource});
        tasy::debugbreak_fail_unless(
            insertion.second,
            "error: resource type already registered in call to add_resource<T>()"
        );

        zawarudo.register_resource(new_resource, resource);
        return zawarudo.get_registered_resource(new_resource).raw();
    }
    template<typename T>
    tasy::resource ecs::add_resource(const T& resource) {
        const tasy::resource new_resource = zawarudo.allocate_resource();
        const auto insertion = resource_from_type.insert({std::type_index{typeid(T)}, new_resource});
        tasy::debugbreak_fail_unless(
            insertion.second,
            "error: resource type already registered in call to add_resource<T>()"
        );

        zawarudo.register_resource(new_resource, resource);
        return zawarudo.get_registered_resource(new_resource).raw();
    }
    template<typename T, typename ...Args>
    tasy::resource ecs::add_resource(Args&&... args) {
        const tasy::resource new_resource = zawarudo.allocate_resource();
        const auto insertion = resource_from_type.insert({std::type_index{typeid(T)}, new_resource});
        tasy::debugbreak_fail_unless(
            insertion.second,
            "error: resource type already registered in call to add_resource<T>()"
        );

        zawarudo.register_resource(new_resource, std::forward<Args>(args)...);
        return zawarudo.get_registered_resource(new_resource).raw();
    }
    template <typename T>
    void ecs::destroy_resource(tasy::resource res) {
        zawarudo.unregister_resource(res);
        zawarudo.free_resource(res);
    }
    template <typename T>
    void ecs::destroy_resource() {
        const auto it = resource_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != resource_from_type.end(), "error: resource type not registered in call to destroy_resource<T>()");
        const tasy::resource res_id = it->second;
        resource_from_type.erase(it);
        destroy_resource<T>(res_id);
    }

    template <typename T>
    T& ecs::find_resource(const resource resource_id) {
        return zawarudo.find_resource<T>(resource_id);
    }
    template <typename T>
    const T& ecs::find_resource(const resource resource_id) const {
        return zawarudo.find_resource<T>(resource_id);
    }
    template <typename T>
    auto ecs::find_resource_ok(const resource resource_id) -> std::optional<std::reference_wrapper<T>> {
        return zawarudo.find_resource<T>(resource_id);
    }
    template <typename T>
    auto ecs::find_resource_ok(const resource resource_id) const -> std::optional<std::reference_wrapper<const T>> {
        return zawarudo.find_resource<T>(resource_id);
    }


    template <typename T>
    T& ecs::find_resource() {
        const auto it = resource_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != resource_from_type.end(), "error: resource type not registered in call to find_resource<T>()");
        return zawarudo.find_resource<T>(it->second);
    }
    template <typename T>
    const T& ecs::find_resource() const {
        const auto it = resource_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != resource_from_type.end(), "error: resource type not registered in call to find_resource<T>()");
        return zawarudo.find_resource<T>(it->second);
    }
    template <typename T>
    auto ecs::find_resource_ok() -> std::optional<std::reference_wrapper<T>> {
        const auto it = resource_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != resource_from_type.end(), "error: resource type not registered in call to find_resource<T>()");
        return zawarudo.find_resource<T>(it->second);
    }
    template <typename T>
    auto ecs::find_resource_ok() const -> std::optional<std::reference_wrapper<const T>> {
        const auto it = resource_from_type.find(std::type_index{typeid(T)});
        tasy::debugbreak_fail_unless(it != resource_from_type.end(), "error: resource type not registered in call to find_resource<T>()");
        return zawarudo.find_resource<T>(it->second);
    }
}