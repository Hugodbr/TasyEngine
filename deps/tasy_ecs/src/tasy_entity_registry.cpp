#include <utility>
#include "tasy_entity_registry.hpp"

tasy::entity tasy::entity_registry::allocate_entity() {
    auto identifier = allocator.allocate();
    auto &stored = allocator.identifiers.at(identifier.read_index());
    tasy::debugbreak_fail_unless(
        stored.raw() == identifier.raw(),
        "fatal error: mismatch, in call to allocate_entity(), between the returned identifier and the stored value."
    );
    set_identifier_unregistered(stored);
    return stored.raw();
}

void tasy::entity_registry::register_entity(const entity id) {
    const auto identifier = make_identifier_from_unchecked<entity_id>(id);
    
    const entity index = identifier.read_index();
    if (is_identifier_invalid(identifier)) { // Does not come from a call to `allocate_entity`: bits start with 0x11...
        static constexpr entity_id invalid_identifier{make_entity_from_external_unchecked(
            registrable_identifier_traits<entity>::mask_index_invalid_type::value
        )};
        if (index >= allocator.identifiers.size()) {
            const std::size_t new_size = static_cast<std::size_t>(index + 1ull);
            allocator.identifiers.reserve(
                (std::max)(allocator.identifiers.size() << 1ull, new_size)
            ); // prevent non-amortized linear growth
            allocator.identifiers.resize(new_size, invalid_identifier);
            auto &stored = allocator.identifiers.at(index);
            
            stored.write_index(index);
            unset_identifier_unregistered(stored);
        } else {
            auto &stored = allocator.identifiers.at(index);
            if (stored.raw() != invalid_identifier.raw()) tasy_unlikely {
                tasy::debugbreak_fail_message(
                    "error: mismatch, in call to register_entity(), on the argument `id` with the stored value, "
                    "for an identifier that does not come from a call to allocate_entity()."
                );
            }
            stored.write_index(index);
            unset_identifier_unregistered(stored);
        }
    } else { // Comes from a call to `allocate_entity`: bits start with 0x01...
        if (index >= allocator.identifiers.size()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: index out of bounds, in call to register_entity(), on the argument `id`."
            );
        }
        tasy::expect_never(index >= allocator.identifiers.size());

        auto &stored = allocator.identifiers.at(index);
        if (stored.raw() != identifier.raw()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: mismatch, in call to register_entity(), on the argument `id` with the stored value."
            );
        }
        unset_identifier_unregistered(stored);
    }
}

void tasy::entity_registry::unregister_entity(const entity id) {
    const auto identifier = make_identifier_from_unchecked<entity_id>(id);
    const entity index = identifier.read_index();
    if (index >= allocator.identifiers.size()) tasy_unlikely {
        tasy::debugbreak_fail_message(
            "error: index out of bounds, in call to unregister_entity(), on the argument `id`."
        );
    }
    tasy::expect_never(index >= allocator.identifiers.size());
    
    auto &stored = allocator.identifiers.at(index);
    if (stored.read_index() != index) tasy_unlikely {
        tasy::debugbreak_fail_message(
            "error: mismatch, in call to unregister_entity(), on the argument `id` with the stored value."
        );
    }

    const bool already_unregistered = is_identifier_unregistered(stored);
    if (already_unregistered) tasy_unlikely {
        tasy::debugbreak_fail_message(
            "error: called unregister_entity() on an entity that has already been unregistered."
        );
    }
    tasy::expect_never(already_unregistered);

    set_identifier_unregistered(stored);
    if (is_identifier_invalid(stored)) { // Does not come from a call to `allocate_entity` but IS REGISTERED: bits start with 0x11...
        stored.write_index(registrable_identifier_traits<entity>::mask_index_invalid_type::value);
    } // else { // Comes from a call to `allocate_entity` and IS REGISTERED: bits start with 0x00... }
}

void tasy::entity_registry::free_entity(const entity id) {
    const auto identifier = make_identifier_from_valid<entity_id>(id);
    const bool still_registered = !is_identifier_unregistered(identifier);
    if (still_registered) tasy_unlikely {
        tasy::debugbreak_fail_message(
            "error: called free_entity() on an entity that has not been unregistered."
        );
    }
    tasy::expect_never(still_registered);

    allocator.free(identifier);
}

extern inline constexpr tasy::entity tasy::make_entity_from_external_unchecked(const entity_id::value_type external_id);
extern inline constexpr tasy::entity tasy::make_entity_from_external(const entity_id::value_type external_id);