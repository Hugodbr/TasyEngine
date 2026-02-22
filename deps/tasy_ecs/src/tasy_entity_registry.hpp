#ifndef TASY_ENTITY_REGISTRY_HPP
#define TASY_ENTITY_REGISTRY_HPP

#include <tasy_identifier_allocator.hpp>
#include "tasy_entity.hpp"

namespace tasy {
    struct entity_registry {
        identifier_allocator<entity_id> allocator{};

        entity allocate_entity();
        void register_entity(const entity id);
        void unregister_entity(const entity id);
        void free_entity(const entity id);
    };

    inline constexpr entity make_entity_from_external_unchecked(const entity_id::value_type external_id) {
        return external_id
            | registrable_identifier_traits<entity>::mask_unregistered_type::value
            | validity_traits<entity>::mask_invalid_type::value;
    }
    inline constexpr entity make_entity_from_external(const entity_id::value_type external_id) {
        if (external_id >= registrable_identifier_traits<entity>::mask_index_invalid_type::value) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: external entity id is out of bounds, in call to make_entity_from_external()."
            );
        }
        tasy::expect_never(external_id >= registrable_identifier_traits<entity>::mask_index_invalid_type::value);

        return make_entity_from_external_unchecked(external_id);
    }
}

#endif
