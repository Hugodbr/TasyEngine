#include "tasy_ecs.hpp"
namespace tasy {
    void ecs::destroy_raw() {
		component_from_type.clear();
		zawarudo.destroy_raw();
    }

	entity_valid_result ecs::is_entity_valid(const tasy::entity entity) const {
		return zawarudo.is_entity_valid(entity);
	}

    tasy::entity ecs::create_entity() {
        tasy::entity new_entity = zawarudo.allocate_entity();
		zawarudo.register_entity(new_entity);
		return zawarudo.get_registered_entity(new_entity).raw();
    }
    void ecs::erase_entity(tasy::entity ent) {
		zawarudo.unregister_entity(ent);
		zawarudo.free_entity(ent);
	}
}