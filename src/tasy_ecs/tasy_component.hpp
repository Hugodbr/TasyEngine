#ifndef TASY_COMPONENT_HPP
#define TASY_COMPONENT_HPP

#include <tasy_identifier.hpp>
#include "tasy_registrable.hpp"

namespace tasy {
    // TODO: add compile option to select underlying component id type
    using component_id_underlying_type = std::size_t;
    using component_id = identifier<
        component_id_underlying_type,
        identifier_traits,
        validity_traits,
        registrable_traits
    >;
    using component = component_id::value_type;
}


#endif
