#include "tasy_world.hpp"

namespace tasy {

    void tasy::world::destroy_storages_raw() {
        for (auto& storage : storages.iter()) {
            storage.destroy_raw();
        }
        storages.clear();
    }

    void tasy::world::destroy_raw() {
        destroy_storages_raw();

        // TODO: move each to their respective destroy function
        resource_store.resources.clear();
        entities.allocator.identifiers.clear();
        components.allocator.identifiers.clear();
        resources.allocator.identifiers.clear();
    }

    tasy::entity tasy::world::allocate_entity()
    {
        return entities.allocate_identifier();
    }
    void tasy::world::register_entity(const entity id) {
        entities.register_identifier(id);
    }
    void tasy::world::unregister_entity(const entity id) {
        /*
        tasy::unimplemented_fail(
            "unimplemented error: world::unregister_entity() is not yet implemented. "
            "It needs to erase all components of the entity from their respective storages, "
            "and then unregister the entity identifier."
        );
        */
        for (auto& storage : storages.iter()) {
            storage.erase_raw_ok(id);
        }
        auto updated_id = entities.get_identifier_registered_expect(id); // Check that the entity is registered, and get its identifier for later use.
        entities.unregister_identifier(updated_id.raw());
    }
    void tasy::world::free_entity(const entity id) {
        auto updated_id = entities.get_identifier_unregistered_expect(id);
        entities.free_identifier(updated_id.raw());
    }

    tasy::entity_valid_result tasy::world::is_entity_valid(const entity id) const {
        // FIXME: should be in registry
        const auto identifier = make_identifier_from_unchecked<tasy::entity_id>(id);
        const auto index = identifier.read_index();
        tasy::debugbreak_fail_unless(
            index < entities.allocator.identifiers.size(),
            "fatal error: index out of bounds, in call to world::is_entity_valid(), on the argument `id`."
        );
        const auto& stored = entities.allocator.identifiers.at(index);

        if (stored.read_index() != index) tasy_unlikely{
            return entity_valid_result::invalid_mismatched;
        }
        else if (is_identifier_unregistered(stored)) tasy_unlikely{
         return entity_valid_result::invalid_unregistered;
        }
        else {
            return entity_valid_result::valid;
        }
    }

    tasy::component tasy::world::allocate_component() {
        return components.allocate_identifier();
    }
    void tasy::world::register_component_sized(const component id, const std::size_t component_size) {
        components.register_identifier(id);
        const auto stored = get_registered_component(id);
        storages.insert(
            stored.read_index(),
            storage{
                .components{},
                .component_size = component_size,
                .flags = storage::flags::flags_none
            }
        );
    }
    void tasy::world::register_component(const component id) {
        components.register_identifier(id);
        const auto stored = get_registered_component(id);
        storages.insert(stored.read_index(), storage{});
        tasy::unimplemented_fail(
            "deprecation error: this functionality is now incomplete, "
            "as we require to know the size of the component to be registered in order to create its storage."
            "Please use `register_component_sized` instead."
        );
    }
    void tasy::world::unregister_component(const component id) {
        const auto stored = get_registered_component(id);
        storages.erase(stored.read_index());
        components.unregister_identifier(id);
    }
    void tasy::world::free_component(const component id) {
        components.free_identifier(id);
    }

    tasy::resource tasy::world::allocate_resource() {
        return resources.allocate_identifier();
    }
    void tasy::world::unregister_resource(const resource id) {
        const auto stored = get_registered_resource(id);
        resource_store.erase(stored.read_index());
        resources.unregister_identifier(id);
    }
    void tasy::world::free_resource(const resource id) {
        resources.free_identifier(id);
    }

    size_t tasy::world::get_number_of_components() const
    {
        return storages.size();
    }

    tasy::entity_id tasy::world::get_registered_entity(const entity id) const {
        return entities.get_identifier_registered_expect(id);
    }
    tasy::component_id tasy::world::get_registered_component(const component id) const {
        return components.get_identifier_registered_expect(id);
    }
    tasy::resource_id tasy::world::get_registered_resource(const resource id) const {
        return resources.get_identifier_registered_expect(id);
    }

    bool tasy::world::has_component(const component component_id, const entity ent) const {
        //auto sto = find_storage(component_id);

        return storages.at(get_registered_component(component_id).read_index()).has(get_registered_entity(ent).read_index());
    }
}