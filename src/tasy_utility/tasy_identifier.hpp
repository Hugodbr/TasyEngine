#ifndef TASY_IDENTIFIER_HPP
#define TASY_IDENTIFIER_HPP

#include <type_traits>
#include <cstddef>
#include <cassert>
#include <cstdlib>

#include "tasy_type_list.hpp"
#include "tasy_error.hpp"

    /**-------------------------------------------------------------------------------------------------------------------
     * Unique identifiers for tasy.
     * Able to store special information in some of its bits. For this see identifiers_traits on this same file
     * -------------------------------------------------------------------------------------------------------------------
     * To create identifiers of types already defined is strongly encouraged to use tasy_identifier_allocator.hpp
     * 
     * To create a new type of identifiers:
        * using new_id_t = identifier<std::size_t, identifier_traits, validity_traits, new_trait, ... (extra traits)>;
     * 
     * To create new type of traits:
        * //I is type of id, X is the number of bytes to reserve
        * struct new_trait : public identifier_traits_push_meta_t<identifier_traits<I>, X ull>{}
     * -------------------------------------------------------------------------------------------------------------------
     * To read or write a trait use:
        * id.read_meta<new_trait>()
        * id.write_meta<new_trait>(new_trait_value)
     * 
     * To read the index (trait less value) of an identifier use:
        * id.read_index()
        * id.write_index(new_index_value)
     */

namespace tasy {
    /**
     * Allows to reserve the leftmost bits of an identifier to store adittional information
     */
    template <typename I>
    struct identifier_traits {
        //The underlying type of this idenitifer trait, usually an unsigned integer valye.
        using value_type = I;
        //The size in bytes of this trait.
        using value_type_size = std::integral_constant<std::size_t, sizeof(value_type)>;
        //The size in bits of this trait (value_type_size * 8)
        using value_type_bits = std::integral_constant<std::size_t, value_type_size::value << 3ull>;
        //Sets to 1 all bits that this trait uses.
        template <typename Offset, typename Bits>
        using make_mask = std::integral_constant<
            value_type,
            ((1ull << Bits::value) - 1ull) << Offset::value
        >;
        /** ??
         * Basically recieves a type and a value
         * And builds a variable of that type with the value.
         * 
         * Possible implementation of std::integral_constant
         * template<class T, T v>
            struct integral_constant
            {
                static constexpr T value = v;
                using value_type = T;
                using type = integral_constant; // using injected-class-name
                constexpr operator value_type() const noexcept { return value; }
                constexpr value_type operator()() const noexcept { return value; } // since c++14
            };
         */
        using offset_index_type = std::integral_constant<value_type, 0ull>;
        // ?? Value is = (number_of_bits - 0.25*number_of_bits) = 0.75*number_of_bits
        using bits_index_type = std::integral_constant<
            value_type,
            value_type_bits::value - (value_type_bits::value >> 2ull)
        >;
        // ?? Builds a bit mask (set to 1 all bits with valid information for this trait)
        using mask_index_type = make_mask<offset_index_type, bits_index_type>;
        // ??
        using offset_meta_type = std::integral_constant<
            value_type,
            offset_index_type::value + bits_index_type::value
        >;
        // ??
        using bits_meta_type = std::integral_constant<
            value_type,
            value_type_bits::value - offset_meta_type::value
        >;
        // Mask for ??
        using mask_meta_type = make_mask<offset_meta_type, bits_meta_type>;
    };

    /**
     * Class to create new types of identifier traits 
     * Recieves the number of bytes to reserve and the type the trait must return when read
     * To create a new trait do: 
        * //I is type of id, X is the number of bytes to reserve
        * struct new_trait : public identifier_traits_push_meta_t<identifier_traits<I>, X ull>{}
    */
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

    /**Specific trait.
     * Stores 1 bit in order to ask if the identifier is valid or not
    */
    template <typename I>
    struct validity_traits : public identifier_traits_push_meta_t<identifier_traits<I>, 1ull> {
        using base_traits = identifier_traits_push_meta_t<identifier_traits<I>, 1ull>;
        
        using offset_invalid_type = base_traits::offset_allocated_type;
        using bits_invalid_type = base_traits::bits_allocated_type;
        using mask_invalid_type = base_traits::mask_allocated_type;

        // using bits_meta_type = base_traits::bits_meta_type;
    };

    /**
     * Identifier type
     * Can store identifier_traits (bits reserved to store specific info)
     * Create a new identifier type this way:
        * using new_id_t = identifier<std::size_t, identifier_traits, validity_traits, ... (extra traits)>; 
     */
    template <typename T, template <typename S> typename ...Traits>
    struct identifier {
        //List of all traits this id uses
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
        // XXX: default member initialization has been removed to make identifier a trivially default constructible type (POD).
        // Always initialize instances of identifiers.
        // value_type value{};
        value_type value;

        /**
         * Reads the integer value of this identifier. With its traits and all.
         * It's real rare you will need this value, consider using read_index instead
        */
        constexpr value_type raw() const;
        /**
         * Gets a reference to the integer value of this identifier. With its traits and all.
         * It's real rare you will need this value, consider using read_index instead
        */
        constexpr value_type &raw();
        /**
         * Read only the numeric index of this identifier. All its traits will be readen as their bits were set to 0
         */
        constexpr value_type read_index() const;
        /**
         * Write only the numeric index of this identifier. You cannot modify traits value with a call to this function 
         */
        constexpr void write_index(const value_type index);
        
        /**
         * Allows to read info from a trait this way:
         * auto readen_value = node.read_meta<validity_traits>();
         * Substitute validity_traits with the type of the trait you wish to read
         */
        template <template <typename S> typename Trait>
        constexpr value_type read_meta() const;
        /**
         * Allows to write info from a trait this way:
         * node.write_meta<validity_traits>(new_value);
         * Substitute validity_traits with the type of the trait you wish to read
         */
        template <template <typename S> typename Trait>
        constexpr void write_meta(const value_type meta);
        /**
         * Allows to read info from a trait this way:
         * auto readen_value = node.read_meta<numeric_index_of_trait_for_this_id>();
         * Substitute validity_traits with the type of the trait you wish to read
         */
        template <std::size_t TraitIndex>
        constexpr value_type read_meta() const;
        /**
         * Allows to write info from a trait this way:
         * node.write_meta<numeric_index_of_trait_for_this_id>(new_value);
         * Substitute validity_traits with the type of the trait you wish to read
         */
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

    /**
     * Returns true if the identifier is invalid. This info is stored in a trait of type validity_traits
     */
    template <typename I>
    constexpr bool is_identifier_invalid(const I identifier);
    /**
     * Sets this identifier as invalid. This info is stored in a trait of type validity_traits
     */
    template <typename I>
    constexpr void set_identifier_invalid(I &identifier);
    /**
     * Sets this identifier as valid. This info is stored in a trait of type validity_traits
     */
    template <typename I>
    constexpr void unset_identifier_invalid(I &identifier);
    /**
     * Sets the identifier as valid if it's not, as invalid otherwise. This info is stored in a trait of type validity_traits
     */
    template <typename I>
    constexpr void toggle_identifier_invalid(I &identifier);
    /**
     * It is strongly discouraged to use this function, use tasy_identifier_allocator.hpp when possible
     * 
     * Returns an identifier built with integer type id. This function does not check if the id created this way will be valid
     */
    template <typename I>
    constexpr I make_identifier_from_unchecked(const typename I::value_type id);
    /**
     * It is strongly discouraged to use this function, use tasy_identifier_allocator.hpp when possible
     * 
     * Returns an identifier built with integer type id. The id given must be valid, therefore not marked as invalid
     */
    template <typename I>
    constexpr I make_identifier_from_valid(const typename I::value_type id);
    /**
     * It is strongly discouraged to use this function, use tasy_identifier_allocator.hpp when possible
     * 
     * Returns an identifier built with integer type id. The id given must be invalid, therefore marked as invalid
     */
    template <typename I>
    constexpr I make_identifier_from_invalid(const typename I::value_type id);

    /**
     * Returns the index (no traits taken into account) of the identifier given.
     * This function does not check if the identifier is invalid
     */
    template <typename I>
    constexpr typename I::value_type read_index_from_identifier_unchecked(const I identifier);
    /**
     * Returns the index (no traits taken into account) of the identifier given.
     * The identifier must be valid
     */
    template <typename I>
    constexpr typename I::value_type read_index_from_identifier_valid(const I identifier);
    /**
     * Returns the index (no traits taken into account) of the identifier given.
     * The identifier must be invalid
     */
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
