#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include <tasy_identifier.hpp>
#include <tasy_type_list.hpp>
#include "tasy_registrable.hpp"

namespace tasy {
    // TODO: add compile option to select underlying entity id type
    using entity_id_underlying_type = std::size_t;
    using entity_id = identifier<
        entity_id_underlying_type,
        identifier_traits,
        validity_traits,
        registrable_traits
    >;
    using entity = entity_id::value_type;
}


#endif
