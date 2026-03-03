#ifndef TASY_COMPONENT_HPP
#define TASY_COMPONENT_HPP

#include <tasy_identifier.hpp>
#include "tasy_registrable.hpp"

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE:
 * Ver tasy_world.hpp. Tiene una capa de abstracción sobre todo esto, es posible que no necesites acceder aquí.
 * ver todos los métodos que tienen que ver con componentes
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * Esto define lo que es un componente (el id) en nuestro juego.
 * Es un tipo entero size_t (unsigned long long int). Del que reservamos algunos de los primeros bits para flags.
 * Como por ejemplo si ha sido registrado o si es valido
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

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
