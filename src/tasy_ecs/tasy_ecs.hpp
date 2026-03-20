#pragma once

#include "tasy_world.hpp"

namespace tasy {
	struct ecs {
        // The world, but it's a JOJO reference https://www.youtube.com/watch?v=NRBqnKjJ8AE
        tasy::world zawarudo;
        void init();
        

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
        enum engine_cmp_ids {
            NODE_CMP_ID,
            ENTITY_CMP_ID,
            CAMERA_CMP_ID,
            LIGHT_CMP_ID,
            POSITION_CMP_ID,
            ORIENTATION_CMP_ID,
            SCALE_CMP_ID,
            SPEAKER_CMP_ID,
            BANK_CMP_ID,
            LISTENER_CMP_ID,
            BUTTON_CMP_ID,
            IMAGE2D_CMP_ID,
            RECT_CMP_ID,
            //Add here your components
            ENGINE_CMP_COUNT
        };
        tasy::component get_engine_cmp_id(engine_cmp_ids id) const { return engine_component_ids_values[id]; }
        tasy::component register_component();
		void unregister_component(tasy::component cmp_id);
		template<typename T>
		void add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, Params&&...);
        template<typename T>
        void add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        void add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, Params&&...);

        //ENTITIES
        tasy::entity create_entity();
        void erase_entity(tasy::entity ent);

        template <typename ...Ts, typename ...Components>
        view_leading<Ts...> iter_leading(Components ...pools);
        template <typename ...Ts, typename ...Components>
        view<Ts...> iter(Components ...pools);

        template <typename T>
        T& find(const component component_id, const entity entity_id);
        template <typename T>
        const T& find(const component component_id, const entity entity_id) const;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const component component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;
        template<typename T>
        T& find(const engine_cmp_ids component_id, const entity entity_id);
        template <typename T>
        const T& find(const engine_cmp_ids component_id, const entity entity_id) const;
        template <typename T>
        auto find_ok(const engine_cmp_ids component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>;
        template <typename T>
        auto find_ok(const engine_cmp_ids component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>;
        const bool has_component(const engine_cmp_ids cmp_id, const entity entity_id)const;
        const bool has_component(const tasy::component cmp_id, const entity entity_id)const;
    private:
		tasy::component engine_component_ids_values[ENGINE_CMP_COUNT];
	};
    template<typename T>
    inline void ecs::add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value)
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
    inline void ecs::add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, T&& component_value)
    {
        zawarudo.insert(get_engine_cmp_id(cmp_id), ent_id, std::move(component_value));
    }
    template<typename T>
    inline void ecs::add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, const T& component_value)
    {
        zawarudo.insert(get_engine_cmp_id(cmp_id), ent_id, component_value);
    }
    template<typename T, typename ...Params>
    inline void ecs::add_component(engine_cmp_ids cmp_id, tasy::entity ent_id, Params&& ...p)
    {
        zawarudo.emplace<T>(get_engine_cmp_id(cmp_id), ent_id, std::forward<Params>(p)...);
    }
    template<typename ...Ts, typename ...Components>
    inline view_leading<Ts...> ecs::iter_leading(Components ...pools)
    {
        return zawarudo.iter_leading<Ts...>(get_engine_cmp_id(pools)...);
    }
    template<typename ...Ts, typename ...Components>
    inline view<Ts...> ecs::iter(Components ...pools)
    {
        return zawarudo.iter<Ts...>(get_engine_cmp_id(pools)...);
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
    inline T& ecs::find(const engine_cmp_ids component_id, const entity entity_id)
    {
		return zawarudo.find<T>(get_engine_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline const T& ecs::find(const engine_cmp_ids component_id, const entity entity_id) const
    {
		return zawarudo.find<T>(get_engine_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const engine_cmp_ids component_id, const entity entity_id) -> std::optional<std::reference_wrapper<T>>
    {
		return zawarudo.find_ok<T>(get_engine_cmp_id(component_id), entity_id);
    }
    template<typename T>
    inline auto ecs::find_ok(const engine_cmp_ids component_id, const entity entity_id) const -> std::optional<std::reference_wrapper<const T>>
    {
		return zawarudo.find_ok<T>(get_engine_cmp_id(component_id), entity_id);
    }
}