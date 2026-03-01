#ifndef TASY_IDENTIFIER_HPP
#define TASY_IDENTIFIER_HPP

#include <type_traits>
#include <cstddef>
#include <cassert>
#include <cstdlib>

#include "tasy_type_list.hpp"
#include "tasy_error.hpp"

namespace tasy {
    template <typename I>
    struct identifier_traits {
        using value_type = I;
        using value_type_size = std::integral_constant<std::size_t, sizeof(value_type)>;
        using value_type_bits = std::integral_constant<std::size_t, value_type_size::value << 3ull>;
        
        template <typename Offset, typename Bits>
        using make_mask = std::integral_constant<
            value_type,
            ((1ull << Bits::value) - 1ull) << Offset::value
        >;

        using offset_index_type = std::integral_constant<value_type, 0ull>;
        using bits_index_type = std::integral_constant<
            value_type,
            value_type_bits::value - (value_type_bits::value >> 2ull)
        >;
        using mask_index_type = make_mask<offset_index_type, bits_index_type>;

        using offset_meta_type = std::integral_constant<
            value_type,
            offset_index_type::value + bits_index_type::value
        >;
        using bits_meta_type = std::integral_constant<
            value_type,
            value_type_bits::value - offset_meta_type::value
        >;
        using mask_meta_type = make_mask<offset_meta_type, bits_meta_type>;
    };

    template <typename BaseTraits, std::size_t Bits>
    struct identifier_traits_push_meta {
        struct traits : public BaseTraits {
            using base_traits = BaseTraits;
            static_assert(Bits <= base_traits::bits_meta_type::value, "static error: not enough bits available in identifier_traits to push meta");
            using bits_meta_type = std::conditional_t<
                base_traits::bits_meta_type::value >= Bits,
                std::integral_constant<typename base_traits::value_type, base_traits::bits_meta_type::value - Bits>,
                std::integral_constant<typename base_traits::value_type, 0ull>
            >;

            using offset_allocated_type = std::integral_constant<
                typename base_traits::value_type,
                base_traits::offset_meta_type::value + bits_meta_type::value
            >;
            using bits_allocated_type = std::integral_constant<typename base_traits::value_type, Bits>;
            using mask_allocated_type = typename base_traits::template make_mask<offset_allocated_type, bits_allocated_type>;
        };
        using type = traits;
    };
    template <typename BaseTraits, std::size_t Bits>
    using identifier_traits_push_meta_t = typename identifier_traits_push_meta<BaseTraits, Bits>::type;


    template <typename I>
    struct validity_traits : public identifier_traits_push_meta_t<identifier_traits<I>, 1ull> {
        using base_traits = identifier_traits_push_meta_t<identifier_traits<I>, 1ull>;
        
        using offset_invalid_type = base_traits::offset_allocated_type;
        using bits_invalid_type = base_traits::bits_allocated_type;
        using mask_invalid_type = base_traits::mask_allocated_type;

        // using bits_meta_type = base_traits::bits_meta_type;
    };


    template <typename T, template <typename S> typename ...Traits>
    struct identifier {
        using traits_list = type_list<Traits<T>...>;
        static_assert(!type_list_empty_v<traits_list>, "error: identifier must have at least one trait");
        using traits_main = type_list_front_t<traits_list>;

        static_assert(
            std::conjunction_v<std::is_same<typename traits_main::value_type, typename Traits<T>::value_type>...>,
            "error: all traits must be of type identifier_traits<T>"
        );
        static_assert(
            std::conjunction_v<std::is_same<typename traits_main::mask_index_type, typename Traits<T>::mask_index_type>...>,
            "error: all traits must have the same mask_index_type"
        );

        using value_type = traits_main::value_type;
        value_type value{};

        constexpr value_type raw() const;
        constexpr value_type &raw();

        constexpr value_type read_index() const;
        constexpr void write_index(const value_type index);
        
        
        template <template <typename S> typename Trait>
        constexpr value_type read_meta() const;
        template <template <typename S> typename Trait>
        constexpr void write_meta(const value_type meta);

        template <std::size_t TraitIndex>
        constexpr value_type read_meta() const;
        template <std::size_t TraitIndex>
        constexpr void write_meta(const value_type meta);
    };

    template <typename T, template <typename S> typename ...Traits>
    inline constexpr identifier<T, Traits...>::value_type identifier<T, Traits...>::raw() const {
        return value;
    }
    template <typename T, template <typename S> typename ...Traits>
    inline constexpr identifier<T, Traits...>::value_type &identifier<T, Traits...>::raw() {
        return value;
    }

    template <typename T, template <typename S> typename ...Traits>
    inline constexpr identifier<T, Traits...>::value_type identifier<T, Traits...>::read_index() const {
        return (value & traits_main::mask_index_type::value) >> traits_main::offset_index_type::value;
    }
    template <typename T, template <typename S> typename ...Traits>
    inline constexpr void identifier<T, Traits...>::write_index(const value_type index) {
        value =
            (value & ~traits_main::mask_index_type::value)
            | ((index << traits_main::offset_index_type::value) & traits_main::mask_index_type::value);
    }

    template <typename T, template <typename S> typename ...Traits>
    template <template <typename S> typename Trait>
    inline constexpr typename identifier<T, Traits...>::value_type identifier<T, Traits...>::read_meta() const {
        return (value & Trait<T>::mask_allocated_type::value) >> Trait<T>::offset_allocated_type::value;
    }
    template <typename T, template <typename S> typename ...Traits>
    template <template <typename S> typename Trait>
    inline constexpr void identifier<T, Traits...>::write_meta(const value_type meta) {
        value =
            (value & ~Trait<T>::mask_allocated_type::value)
            | ((meta << Trait<T>::offset_allocated_type::value) & Trait<T>::mask_allocated_type::value);
    }

    template <typename T, template <typename S> typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr typename identifier<T, Traits...>::value_type identifier<T, Traits...>::read_meta() const {
        using Trait = type_list_at_t<traits_list, TraitIndex>;
        return (value & Trait::mask_allocated_type::value) >> Trait::offset_allocated_type::value;
    }
    template <typename T, template <typename S> typename ...Traits>
    template <std::size_t TraitIndex>
    inline constexpr void identifier<T, Traits...>::write_meta(const value_type meta) {
        using Trait = type_list_at_t<traits_list, TraitIndex>;
        value =
            (value & ~Trait::mask_allocated_type::value)
            | ((meta << Trait::offset_allocated_type::value) & Trait::mask_allocated_type::value);
    }

    
    template <typename I>
    constexpr bool is_identifier_invalid(const I identifier);
    template <typename I>
    constexpr void set_identifier_invalid(I &identifier);
    template <typename I>
    constexpr void unset_identifier_invalid(I &identifier);
    template <typename I>
    constexpr void toggle_identifier_invalid(I &identifier);

    template <typename I>
    constexpr I make_identifier_from_unchecked(const typename I::value_type id);
    template <typename I>
    constexpr I make_identifier_from_valid(const typename I::value_type id);
    template <typename I>
    constexpr I make_identifier_from_invalid(const typename I::value_type id);

    template <typename I>
    constexpr typename I::value_type read_index_from_identifier_unchecked(const I identifier);
    template <typename I>
    constexpr typename I::value_type read_index_from_identifier_valid(const I identifier);
    template <typename I>
    constexpr typename I::value_type read_index_from_identifier_invalid(const I identifier);


    template <typename I>
    inline constexpr bool is_identifier_invalid(const I identifier) {
        static_assert(type_list_contains_v<typename I::traits_list, validity_traits<typename I::value_type>>, "static error: identifier type does not have validity_traits");
        return (identifier.raw() & validity_traits<typename I::value_type>::mask_invalid_type::value) != 0;
    }
    template <typename I>
    inline constexpr void set_identifier_invalid(I &identifier) {
        static_assert(type_list_contains_v<typename I::traits_list, validity_traits<typename I::value_type>>, "static error: identifier type does not have validity_traits");
        identifier.raw() |= validity_traits<typename I::value_type>::mask_invalid_type::value;
    }
    template <typename I>
    inline constexpr void unset_identifier_invalid(I &identifier) {
        static_assert(type_list_contains_v<typename I::traits_list, validity_traits<typename I::value_type>>, "static error: identifier type does not have validity_traits");
        identifier.raw() &= ~validity_traits<typename I::value_type>::mask_invalid_type::value;
    }
    template <typename I>
    inline constexpr void toggle_identifier_invalid(I &identifier) {
        static_assert(type_list_contains_v<typename I::traits_list, validity_traits<typename I::value_type>>, "static error: identifier type does not have validity_traits");
        identifier.raw() ^= validity_traits<typename I::value_type>::mask_invalid_type::value;
    }


    template <typename I>
    inline constexpr typename I::value_type read_index_from_identifier_unchecked(const I identifier) {
        return identifier.read_index();
    }
    template <typename I>
    inline constexpr typename I::value_type read_index_from_identifier_valid(const I identifier) {
        if (is_identifier_invalid(identifier)) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called read_index_from_identifier_valid<I>() with an invalid identifier");
        }
        return read_index_from_identifier_unchecked<I>(identifier);
    }
    template <typename I>
    inline constexpr typename I::value_type read_index_from_identifier_invalid(const I identifier) {
        if (!is_identifier_invalid(identifier)) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called read_index_from_identifier_invalid<I>() with a valid identifier");
        }
        return read_index_from_identifier_unchecked<I>(identifier);
    }

    template <typename I>
    inline constexpr I make_identifier_from_unchecked(const typename I::value_type id) {
        return I{id};
    }
    template <typename I>
    inline constexpr I make_identifier_from_valid(const typename I::value_type id) {
        const I result{make_identifier_from_unchecked<I>(id)};
        if (is_identifier_invalid(result)) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called make_identifier_from_valid<I>() with an invalid id");
        }
        return result;
    }
    template <typename I>
    inline constexpr I make_identifier_from_invalid(const typename I::value_type id) {
        const I result{make_identifier_from_unchecked<I>(id)};
        if (!is_identifier_invalid(result)) tasy_unlikely {
            tasy::debugbreak_fail_message("error: called make_identifier_from_invalid<I>() with a valid id");
        }
        return result;
    }
}

#endif
