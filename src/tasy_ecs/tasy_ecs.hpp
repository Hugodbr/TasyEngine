#pragma once

#include "tasy_world.hpp"

namespace tasy {
	struct ecs {
        /**
         * @brief COMPONENTS
         * @note @ChichoRD suggests not to clutter all ids here,
         * but for each component definition to have its own id variable in static memory
         * @example these are examples of two different header and source files, each within their own separate project.
         * No need to mix all component ids in the same file, just have them where they are needed:
         * 
         * ```c++
         * // tasy_position.hpp
         * 
         * extern tasy::component component_id_position;
         * using position = tasy::vec3_f32;
         * 
         * 
         * // tasy_position.cpp
         * tasy::component component_id_position{};
         *
         * 
         * // tasy_speaker.hpp
         * extern tasy::component component_id_speaker;
         * struct speaker {
         *     char sound_name[32];	//Name of the sound
         *     bool mute;
         *     float volumen;
         *     bool loop;
         *     bool threeD;
         *     //3D settings
         *     float min_dist;
         *     float max_dist;
         * };
         *
         *
         * // tasy_speaker.cpp
         * tasy::component component_id_speaker{};
         * ```
         */
        enum cmp_ids : uint8_t {
            POSITION_CMP_ID, // --base
            ORIENTATION_CMP_ID,
            SCALE_CMP_ID, // --end base
            RENDERING_ENTITY_CMP_ID, // --rendering
            WORLD_IMAGE,
            CAMERA_CMP_ID,
            LIGHT_CMP_ID,
			PARTICLE_GENERATOR_CMP_ID,
			NODE_CMP_ID, // -- end rendering
            BUTTON_CMP_ID,      // -- UI
            IMAGE2D_CMP_ID,
            RECT_CMP_ID,        // -- end UI
            SPEAKER_CMP_ID, // --audio
            SPEAKER_CORE_CMP_ID,
            SPEAKER_SPATIAL_CMP_ID,
            BANK_CMP_ID,
            EVENT_CMP_ID,
            LISTENER_CMP_ID,    // -- end audio
            VELOCITY_CMP_ID,// --physics
            ACCELERATION_CMP_ID,
            RB_STATIC_CMP_ID, 
            RB_DYNAMIC_CMP_ID,
            RB_KINEMATIC_CMP_ID,
            PHYSICS_MATERIAL_CMP_ID,
            BOX_COLLIDER_CMP_ID, 
            SPHERE_COLLIDER_CMP_ID, 
            CAPSULE_COLLIDER_CMP_ID,
            BOX_SENSOR_CMP_ID,
            SPHERE_SENSOR_CMP_ID,
            CAPSULE_SENSOR_CMP_ID,
            PLANE_COLLIDER_CMP_ID,
            COLLISION_ID, // -- end physics
            //Add here your components
            ENGINE_CMP_COUNT
        };
        
        // The world, but it's a JOJO reference https://www.youtube.com/watch?v=NRBqnKjJ8AE
        tasy::world zawarudo{};

        template <typename ...Components>
        void init(const std::array<cmp_ids, sizeof...(Components)> &cmp_ids);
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
        void destroy_resource(tasy::resource);

        inline tasy::component get_cmp_id(cmp_ids id) const { return component_ids_values[id]; }
        inline tasy::component get_cmp_id(tasy::component id)const { return id; }
        template <typename T>
        tasy::component register_component();
		void unregister_component(tasy::component cmp_id);
		template<typename T>
		void add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, Params&&...);
        template<typename T>
        void add_component(cmp_ids cmp_id, tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(cmp_ids cmp_id, tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        void add_component(cmp_ids cmp_id, tasy::entity ent_id, Params&&...);

        //ENTITIES
        tasy::entity create_entity();
        void erase_entity(tasy::entity ent);
		//void erase_all_entity_components(tasy::entity ent);

        // BUG: this allows only for components in the tasy::ecs::cmp_id enum to be queried, disallowing user-components
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools) const;
        // BUG: this allows only for components in the tasy::ecs::cmp_id enum to be queried, disallowing user-components
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools) const;
        
        template <typename T>
        T& find(const component component_id, const entity entity_id);
        template <typename T>
        const T& find(const component component_id, const entity entity_id) const;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;
        template<typename T>
        T& find(const cmp_ids component_id, const entity entity_id);
        template <typename T>
        const T& find(const cmp_ids component_id, const entity entity_id) const;
        template <typename T>
        auto find_ok(const cmp_ids component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const cmp_ids component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;
        bool has_component(const cmp_ids cmp_id, const entity entity_id)const;
        bool has_component(const tasy::component cmp_id, const entity entity_id)const;
        template <typename T>
        void erase(const component component_id, const entity entity_id);
        template <typename T>
        bool erase_ok(const component component_id, const entity entity_id);
        template <typename T>
        void erase(const cmp_ids component_id, const entity entity_id);
        template <typename T>
        bool erase_ok(const cmp_ids component_id, const entity entity_id);
		tasy::component component_ids_values[ENGINE_CMP_COUNT];
	};
    template <typename T>
    inline tasy::component ecs::register_component() {
		tasy::component new_component = zawarudo.allocate_component();
        static constexpr std::size_t component_size{
            std::is_empty_v<T> ? 0ul : sizeof(T)
        };
		zawarudo.register_component_sized(new_component, component_size);
		return zawarudo.get_registered_component(new_component).raw();
    }
    template <typename T>
    inline void ecs::add_component(tasy::component cmp_id, tasy::entity ent_id, T &&component_value)
    {
		zawarudo.insert(cmp_id, ent_id, std::move(component_value));
    }
    template<typename T>
    inline void ecs::add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value)
    {
		zawarudo.insert(cmp_id, ent_id, component_value);
    }
    template<typename T, typename ...Params>
    inline void ecs::add_component(tasy::component cmp_id, tasy::entity ent_id, Params&& ...p)
    {
		zawarudo.emplace<T>(cmp_id, ent_id, std::forward<Params>(p)...);
    }
    template<typename T>
    inline void ecs::add_component(cmp_ids cmp_id, tasy::entity ent_id, T&& component_value)
    {
        zawarudo.insert(get_cmp_id(cmp_id), ent_id, std::move(component_value));
    }
    template<typename T>
    inline void ecs::add_component(cmp_ids cmp_id, tasy::entity ent_id, const T& component_value)
    {
        zawarudo.insert(get_cmp_id(cmp_id), ent_id, component_value);
    }
    template<typename T, typename ...Params>
    inline void ecs::add_component(cmp_ids cmp_id, tasy::entity ent_id, Params&& ...p)
    {
        zawarudo.emplace<T>(get_cmp_id(cmp_id), ent_id, std::forward<Params>(p)...);
    }
    template<typename ...Ts, typename ...Components>
    inline view_leading<Ts...> ecs::iter_leading(Components ...pools)
    {
        return zawarudo.iter_leading<Ts...>(get_cmp_id(pools)...);
    }
    template <typename... Ts, typename... Components>
    inline view_leading<Ts...> ecs::iter_leading(Components... pools) const
    {
        return zawarudo.iter_leading<Ts...>(get_cmp_id(pools)...);
    }
    template <typename... Ts, typename... Components>
    inline view<Ts...> ecs::iter(Components... pools)
    {
        return zawarudo.iter<Ts...>(get_cmp_id(pools)...);
    }
        template <typename... Ts, typename... Components>
    inline view<Ts...> ecs::iter(Components... pools) const
    {
        return zawarudo.iter<Ts...>(get_cmp_id(pools)...);
    }
    template<typename T>
    inline T& ecs::find(const component component_id, const entity entity_id)
    {
		return zawarudo.find<T>(component_id, entity_id);
    }
    template<typename T>
    inline const T& ecs::find(const component component_id, const entity entity_id) const
    {
		return zawarudo.find<T>(component_id, entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>
    {
		return zawarudo.find_ok<T>(component_id, entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>
    {
		return zawarudo.find_ok<T>(component_id, entity_id);
    }
    template<typename T>
    inline T& ecs::find(const cmp_ids component_id, const entity entity_id)
    {
		return zawarudo.find<T>(get_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline const T& ecs::find(const cmp_ids component_id, const entity entity_id) const
    {
		return zawarudo.find<T>(get_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const cmp_ids component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>
    {
		return zawarudo.find_ok<T>(get_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const cmp_ids component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>
    {
		return zawarudo.find_ok<T>(get_cmp_id(component_id), entity_id);
    }
    template <typename T>
    void ecs::erase(const component component_id, const entity entity_id) {
        zawarudo.erase<T>(component_id, entity_id);
    }
    template <typename T>
    bool ecs::erase_ok(const component component_id, const entity entity_id) {
        return zawarudo.erase_ok<T>(component_id, entity_id);
    }
    template <typename T>
    void ecs::erase(const cmp_ids component_id, const entity entity_id) {
        zawarudo.erase<T>(get_cmp_id(component_id), entity_id);
    }
    template <typename T>
    bool ecs::erase_ok(const cmp_ids component_id, const entity entity_id) {
        return zawarudo.erase_ok<T>(get_cmp_id(component_id), entity_id);
    }

    template <typename ...Components, std::size_t ...Is>
    tasy_maybe_unused static void ecs_init(ecs &ecs_instance, const std::array<ecs::cmp_ids, sizeof...(Components)> &cmp_ids, std::index_sequence<Is...>) {
        ((ecs_instance.component_ids_values[cmp_ids.at(Is)] = ecs_instance.register_component<Components>()), ...);
    }

    template <typename... Components>
    inline void ecs::init(const std::array<cmp_ids, sizeof...(Components)> &cmp_ids) {
        // for (size_t i = 0; i < ENGINE_CMP_COUNT; ++i) {
        //     component_ids_values[i] = register_component();
        // }
        static_assert(sizeof...(Components) == ENGINE_CMP_COUNT, "fatal error: the number of components provided to ecs::init must be equal to ENGINE_CMP_COUNT");
        ecs_init<Components...>(*this, cmp_ids, std::index_sequence_for<Components...>{});
    }
    template <typename T>
    tasy::resource ecs::add_resource(T &&resource)
    {
        tasy::resource res = zawarudo.allocate_resource();
        zawarudo.register_resource(res, resource);
        return zawarudo.get_registered_resource(res).raw();
    }
    template<typename T>
    tasy::resource ecs::add_resource(const T& resource) {
        tasy::resource res = zawarudo.allocate_resource();
        zawarudo.register_resource(res, resource);
        return zawarudo.get_registered_resource(res).raw();
    }
    template<typename T, typename ...Args>
    tasy::resource ecs::add_resource(Args&&... args) {
        tasy::resource res = zawarudo.allocate_resource();
        zawarudo.register_resource(res, std::forward<Args>(args)...);
        return zawarudo.get_registered_resource(res).raw();
    }
    template <typename T>
    void ecs::destroy_resource(tasy::resource res) {
        zawarudo.unregister_resource(res);
        zawarudo.free_resource(res);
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
}