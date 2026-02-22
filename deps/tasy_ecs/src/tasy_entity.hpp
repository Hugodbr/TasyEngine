#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include <tasy_identifier.hpp>
#include <tasy_type_list.hpp>

namespace tasy {
    template <typename I>
    struct registrable_identifier_traits : public identifier_traits_push_meta_t<validity_traits<I>, 1ull> {
        using base_traits = identifier_traits_push_meta_t<validity_traits<I>, 1ull>;

        using offset_unregistered_type = base_traits::offset_allocated_type;
        using bits_unregistered_type = base_traits::bits_allocated_type;
        using mask_unregistered_type = base_traits::mask_allocated_type;

        using bits_meta_type = base_traits::bits_meta_type;
        
        using mask_index_invalid_type =
            typename base_traits::template make_mask<typename base_traits::offset_index_type, typename base_traits::bits_index_type>;
    };

    // TODO: add compile option to select underlying entity id type
    using entity_id_underlying_type = std::size_t;
    using entity_id = identifier<
        entity_id_underlying_type,
        identifier_traits,
        validity_traits,
        registrable_identifier_traits
    >;
    using entity = entity_id::value_type;


    template <typename I>
    constexpr bool is_identifier_unregistered(const I id);
    template <typename I>
    constexpr void set_identifier_unregistered(I &id);
    template <typename I>
    constexpr void unset_identifier_unregistered(I &id);
    template <typename I>
    constexpr void toggle_identifier_unregistered(I &id);

    template <typename I>
    inline constexpr bool is_identifier_unregistered(const I id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_identifier_traits<typename I::value_type>>,
            "static error: identifier type does not have registrable_identifier_traits"
        );
        return (id.raw() & registrable_identifier_traits<typename I::value_type>::mask_unregistered_type::value) != 0;
    }
    template <typename I>
    inline constexpr void set_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_identifier_traits<typename I::value_type>>,
            "static error: identifier type does not have registrable_identifier_traits"
        );
        id.raw() |= registrable_identifier_traits<typename I::value_type>::mask_unregistered_type::value;
    }
    template <typename I>
    inline constexpr void unset_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_identifier_traits<typename I::value_type>>,
            "static error: identifier type does not have registrable_identifier_traits"
        );
        id.raw() &= ~registrable_identifier_traits<typename I::value_type>::mask_unregistered_type::value;
    }
    template <typename I>
    inline constexpr void toggle_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_identifier_traits<typename I::value_type>>,
            "static error: identifier type does not have registrable_identifier_traits"
        );
        id.raw() ^= registrable_identifier_traits<typename I::value_type>::mask_unregistered_type::value;
    }
}


#endif
