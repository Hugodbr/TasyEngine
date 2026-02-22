#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include <tasy_identifier.hpp>

namespace tasy {
    template <typename I>
    struct registrable_identifier_traits : public identifier_traits<I> {
        using base_traits = identifier_traits_push_meta_t<identifier_traits<I>, 1ull>;

        using offset_unregistered_type = base_traits::offset_allocated_type;
        using bits_unregistered_type = base_traits::bits_allocated_type;
        using mask_unregistered_type = base_traits::mask_allocated_type;

        using bits_meta_type = base_traits::bits_meta_type;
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
