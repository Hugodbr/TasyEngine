#ifndef TASY_COMPONENT_HPP
#define TASY_COMPONENT_HPP

#include <tasy_identifier.hpp>
#include "tasy_registrable.hpp"

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * NOTE: tasy_world has an additional abstraction layer -- please consult tasy_world.hpp.
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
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
