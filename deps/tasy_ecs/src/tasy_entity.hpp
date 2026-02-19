#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include <tasy_identifier.hpp>

namespace tasy {
    template <typename I>
    struct registrable_identifier_traits : public identifier_traits<I> {
        using base_traits = identifier_traits<I>;
        using offset_unresgistered_type = std::integral_constant<
            typename base_traits::value_type,
            base_traits::value_type_bits::value - base_traits::bits_invalid_type::value - 1ull
        >;
        using bits_unregistered_type = std::integral_constant<typename base_traits::value_type, 1ull>;
        using mask_unregistered_type = typename base_traits::template make_mask<offset_unresgistered_type, bits_unregistered_type>;

        using bits_meta_type = std::conditional_t<
            base_traits::bits_meta_type::value >= 1ull,
            std::integral_constant<typename base_traits::value_type, base_traits::bits_meta_type::value - 1ull>,
            std::integral_constant<typename base_traits::value_type, 0ull>
        >;
    };

    // TODO: add compile option to select underlying entity id type
    using entity_id_underlying_type = std::size_t;
    using entity_id = identifier<
        entity_id_underlying_type,
        identifier_traits,
        registrable_identifier_traits
    >;
    using entity = entity_id::value_type;
}


#endif
