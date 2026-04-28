#include "tasy_ecs.hpp"
namespace tasy {
    void ecs::destroy_raw() {
		component_from_type.clear();
		zawarudo.destroy_raw();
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