#include "tasy_ecs.hpp"

namespace tasy {
	void ecs::init() {
		for (size_t i = 0; i < ENGINE_CMP_COUNT; ++i) {
			component_ids_values[i] = register_component();
		}
	}
    void ecs::destroy_raw() {
		zawarudo.destroy_raw();
    }

    tasy::entity ecs::create_entity()
    {
        tasy::entity new_entity = zawarudo.allocate_entity();
		zawarudo.register_entity(new_entity);
		return zawarudo.get_registered_entity(new_entity).raw();
    }
    void ecs::erase_entity(tasy::entity ent)
	{
		zawarudo.unregister_entity(ent);
		zawarudo.free_entity(ent);
	}

	tasy::component ecs::register_component() {
		tasy::component new_component = zawarudo.allocate_component();
		zawarudo.register_component(new_component);
		return zawarudo.get_registered_component(new_component).raw();
	}
	void ecs::unregister_component(tasy::component cmp_id) {
		bool entities_with_this_component_is_zero = zawarudo.storages.at(cmp_id).size() == 0;
		debugbreak_fail_unless(entities_with_this_component_is_zero, "There's still entities with this component attach, but unregister component was called");
		zawarudo.unregister_component(cmp_id);
		zawarudo.free_component(cmp_id);
	}
	bool ecs::has_component(const cmp_ids cmp_id, const entity entity_id)const {
		return zawarudo.has_component(get_cmp_id(cmp_id), entity_id);
	}
	bool ecs::has_component(const tasy::component cmp_id, const entity entity_id)const {
		return zawarudo.has_component(cmp_id, entity_id);
	}
}