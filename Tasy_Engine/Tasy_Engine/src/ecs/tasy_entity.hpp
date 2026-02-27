#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include "../core/tasy_identifier.hpp"
#include "../core/tasy_registrable.hpp"

namespace tasy {
    // TODO: add compile option to select underlying component id type
    using entity_id_underlying_type = std::size_t;

    using entity_id = identifier<
        entity_id_underlying_type,
        identifier_traits,
        validity_traits,
        registrable_traits
    >;

    using entity = entity_id_underlying_type;
}


#endif
