#pragma once

#include "tasy_world.hpp"

namespace tasy {
	struct ecs {
        // The world, but it's a JOJO reference https://www.youtube.com/watch?v=NRBqnKjJ8AE
        tasy::world zawarudo;
        void init();

        //COMPONENTS
        enum engine_cmp_ids {
            NODE_CMP_ID,
            POSITION_CMP_ID,
            SPEAKER_CMP_ID,
            //Add here your components
            ENGINE_CMP_COUNT
        };
        tasy::component get_engine_cmp_id(engine_cmp_ids id){ return engine_component_ids_values[id]; }
        tasy::component register_component();
		void unregister_component(tasy::component cmp_id);
		template<typename T>
		void add_component(tasy::component cmp_id, tasy::entity ent_id, T&& component_value);
        template<typename T>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, const T& component_value);
        template<typename T, typename ...Params>
        void add_component(tasy::component cmp_id, tasy::entity ent_id, Params&&...);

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
}