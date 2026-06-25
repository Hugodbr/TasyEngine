#ifndef TASY_ENTITY_HPP
#define TASY_ENTITY_HPP

#include <tasy_identifier.hpp>
#include <tasy_registrable.hpp>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * NOTE: tasy_world has an additional abstraction layer -- please consult tasy_world.hpp.
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy {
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
