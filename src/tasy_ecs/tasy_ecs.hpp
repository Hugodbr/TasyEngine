#pragma once

#include "tasy_world.hpp"

namespace tasy {
	struct ecs {
        // The world, but it's a JOJO reference https://www.youtube.com/watch?v=NRBqnKjJ8AE
        tasy::world zawarudo;
        void init();
		void cleanup();
        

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
        tasy::component get_engine_cmp_id(tasy::component id) { return id; }
        tasy::component get_engine_cmp_id(engine_cmp_ids id){ return engine_component_ids_values[id]; }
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
}