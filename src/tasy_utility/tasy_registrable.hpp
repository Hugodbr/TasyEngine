#ifndef TASY_REGISTRABLE_HPP
#define TASY_REGISTRABLE_HPP

#include "tasy_identifier.hpp"

namespace tasy {
    template <typename I>
    struct registrable_traits : public identifier_traits_push_meta_t<validity_traits<I>, 1ull> {
        using base_traits = identifier_traits_push_meta_t<validity_traits<I>, 1ull>;

        using offset_unregistered_type = base_traits::offset_allocated_type;
        using bits_unregistered_type = base_traits::bits_allocated_type;
        using mask_unregistered_type = base_traits::mask_allocated_type;

        using bits_meta_type = base_traits::bits_meta_type;
        
        using offset_index_invalid_type = typename base_traits::offset_index_type;
        using bits_index_invalid_type = typename base_traits::bits_index_type;
        using mask_index_invalid_type =
            typename base_traits::template make_mask<offset_index_invalid_type, bits_index_invalid_type>;
    };
    
    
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
            type_list_contains_v<typename I::traits_list, registrable_traits<typename I::value_type>>,
            "[tasy_registrable] static error: identifier type does not have registrable_traits"
        );
        return (id.raw() & registrable_traits<typename I::value_type>::mask_unregistered_type::value) != 0;
    }

    template <typename I>
    inline constexpr void set_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_traits<typename I::value_type>>,
            "[tasy_registrable] static error: identifier type does not have registrable_traits"
        );
        id.raw() |= registrable_traits<typename I::value_type>::mask_unregistered_type::value;
    }

    template <typename I>
    inline constexpr void unset_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_traits<typename I::value_type>>,
            "[tasy_registrable] static error: identifier type does not have registrable_traits"
        );
        id.raw() &= ~registrable_traits<typename I::value_type>::mask_unregistered_type::value;
    }

    template <typename I>
    inline constexpr void toggle_identifier_unregistered(I &id) {
        static_assert(
            type_list_contains_v<typename I::traits_list, registrable_traits<typename I::value_type>>,
            "[tasy_registrable] static error: identifier type does not have registrable_traits"
        );
        id.raw() ^= registrable_traits<typename I::value_type>::mask_unregistered_type::value;
    }
}

#endif