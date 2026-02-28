#ifndef TASY_REGISTRY_HPP
#define TASY_REGISTRY_HPP

#include <cstddef>
#include <utility>
#include <tasy_identifier_allocator.hpp>
#include "tasy_registrable.hpp"


/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí.
 * Pues la mayoría de estas cosas se hacen de manera automatica para componentes, entidades y recursos
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * Lleva la cuenta de cuales de sus integrantes estan registrados y cuales no. Aparte de poder asignar espacio a los nuevos integrantes 
 * intentandolo hacer de forma contigua para mejorar el rendimiento.
 * Esto nos permite saber que entidades, componentes o recursos son validos y optimizar el crear nuevos
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {

    template <typename I>
    struct registry {
        identifier_allocator<I> allocator{};
        using value_type = typename I::value_type;

        // TODO: make constexpr
        value_type allocate_identifier();
        void register_identifier(const value_type id);
        void unregister_identifier(const value_type id);
        void free_identifier(const value_type id);

        I &get_identifier_unchecked(const value_type id);
        I get_identifier_unchecked(const value_type id) const;
        I get_identifier_registered_expect(const value_type id) const;
        I get_identifier_unregistered_expect(const value_type id) const;
    };

    template <typename I>
    inline constexpr typename I::value_type make_identifier_from_external_unchecked(const typename I::value_type external_id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_traits<typename I::value_type>>,
            "static error: identifier type does not have registrable_traits"
        );
        return external_id
            | registrable_traits<typename I::value_type>::mask_unregistered_type::value
            | validity_traits<typename I::value_type>::mask_invalid_type::value;
    }
    template <typename I>
    inline constexpr typename I::value_type make_identifier_from_external(const typename I::value_type external_id) {
        const bool exceeds_unregistered_bound = external_id >= (
            registrable_traits<typename I::value_type>::mask_index_invalid_type::value
            >> registrable_traits<typename I::value_type>::offset_index_invalid_type::value
        );
        if (exceeds_unregistered_bound) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: external identifier value is out of bounds, in call to make_identifier_from_external()."
            );
        }
        tasy::expect_never(exceeds_unregistered_bound);

        return make_identifier_from_external_unchecked<I>(external_id);
    }
    

    template <typename I>
    inline typename registry<I>::value_type registry<I>::allocate_identifier() {
        auto identifier = allocator.allocate();
        auto &stored = allocator.identifiers.at(identifier.read_index());
        tasy::debugbreak_fail_unless(
            stored.raw() == identifier.raw(),
            "fatal error: mismatch, in call to allocate_identifier(), between the returned identifier and the stored value."
        );
        set_identifier_unregistered(stored);
        return stored.raw();
    }

    template <typename I>
    inline void registry<I>::register_identifier(const value_type id) {
        const auto identifier = make_identifier_from_unchecked<I>(id);
    
        const value_type index = identifier.read_index();
        if (is_identifier_invalid(identifier)) { // Does not come from a call to `allocate_identifier`: bits start with 0b11...
            static constexpr I invalid_identifier{make_identifier_from_invalid<I>(
                make_identifier_from_external_unchecked<I>(
                    registrable_traits<typename I::value_type>::mask_index_invalid_type::value
                )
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
                        "error: mismatch, in call to register_identifier(), on the argument `id` with the stored value, "
                        "for an identifier that does not come from a call to allocate_identifier()."
                    );
                }
                stored.write_index(index);
                unset_identifier_unregistered(stored);
            }
        } else { // Comes from a call to `allocate_identifier`: bits start with 0b01...
            if (index >= allocator.identifiers.size()) tasy_unlikely {
                tasy::debugbreak_fail_message(
                    "error: index out of bounds, in call to register_identifier(), on the argument `id`."
                );
            }
            tasy::expect_never(index >= allocator.identifiers.size());

            auto &stored = allocator.identifiers.at(index);
            if (stored.raw() != identifier.raw()) tasy_unlikely {
                tasy::debugbreak_fail_message(
                    "error: mismatch, in call to register_identifier(), on the argument `id` with the stored value."
                );
            }
            unset_identifier_unregistered(stored);
        }

    }

    template <typename I>
    inline void registry<I>::unregister_identifier(const value_type id) {
        auto &stored = get_identifier_unchecked(id);
        const bool unregistered = is_identifier_unregistered(stored);
        if (unregistered) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: called unregister_identifier() on an identifier that has already been unregistered."
            );
        }
        tasy::expect_never(unregistered);

        set_identifier_unregistered(stored);
        if (is_identifier_invalid(stored)) { // Does not come from a call to `allocate_identifier` but IS REGISTERED: bits start with 0b11...
            stored.write_index(registrable_traits<value_type>::mask_index_invalid_type::value);
        } // else { // Comes from a call to `allocate_identifier` and IS REGISTERED: bits start with 0b00... }
    }
    template <typename I>
    inline void registry<I>::free_identifier(const value_type id) {
        const auto identifier = make_identifier_from_valid<I>(id);
        const bool still_registered = !is_identifier_unregistered(identifier);
        if (still_registered) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: called free_identifier() on an identifier that has not been unregistered."
            );
        }
        tasy::expect_never(still_registered);

        allocator.free(identifier);
    }

    template <typename I>
    inline I &registry<I>::get_identifier_unchecked(const value_type id) {
        const auto identifier = make_identifier_from_unchecked<I>(id);
        const typename I::value_type index = identifier.read_index();
        if (index >= allocator.identifiers.size()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: index out of bounds, in call to get_identifier_unchecked(), on the argument `id`."
            );
        }
        tasy::expect_never(index >= allocator.identifiers.size());

        auto &stored = allocator.identifiers.at(index);
        if (stored.read_index() != index) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: mismatch, in call to get_identifier_unchecked(), on the argument `id` with the stored value."
            );
        }
        return stored;
    }
    template <typename I>
    inline I registry<I>::get_identifier_unchecked(const value_type id) const {
        const auto identifier = make_identifier_from_unchecked<I>(id);
        const typename I::value_type index = identifier.read_index();
        if (index >= allocator.identifiers.size()) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: index out of bounds, in call to get_identifier_unchecked(), on the argument `id`."
            );
        }
        tasy::expect_never(index >= allocator.identifiers.size());

        const auto stored = allocator.identifiers.at(index);
        if (stored.read_index() != index) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: mismatch, in call to get_identifier_unchecked(), on the argument `id` with the stored value."
            );
        }
        return stored;
    }
    template <typename I>
    inline I registry<I>::get_identifier_registered_expect(const value_type id) const {
        const auto identifier = get_identifier_unchecked(id);
        if (is_identifier_unregistered(identifier)) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: called get_identifier_registered_expect() on an identifier that is not registered."
            );
        }
        return identifier;
    }
    template <typename I>
    inline I registry<I>::get_identifier_unregistered_expect(const value_type id) const {
        const auto identifier = get_identifier_unchecked(id);
        if (!is_identifier_unregistered(identifier)) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "error: called get_identifier_unregistered_expect() on an identifier that is not unregistered."
            );
        }
        return identifier;
    }
}

#endif
