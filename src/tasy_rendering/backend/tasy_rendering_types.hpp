#pragma once

#include <cstddef>
#include <tasy_identifier.hpp>
#include <Ogre.h>


/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANTE: es muy posible que no necesites nada de esto, tasy_rendering_backend_ogre.hpp hace uso de estos tipos y los devuelve cuando sea necesario.
 * Ver tasy_rendering_backend_ogre.hpp para ver las funciones que necesitareis desde fuera.
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy{
    /**
     * Permite guardar la escena dentro del identificador, de forma que reservamos 6 bits para ello.
     * Esto nos permite tener un máximo de 2^6 = 64 escenas
     * Para saber la escena tasy_rendering_backend_ogre tiene la función find_node_scene(node_id)
     */
    template <typename I>
    struct scene_id_trait : public identifier_traits_push_meta_t<identifier_traits<I>, 6ull> {
        using base_traits = identifier_traits_push_meta_t<identifier_traits<I>, 6ull>;
        
        using offset_scene_id_type = base_traits::offset_allocated_type;
        using bits_scene_id_type = base_traits::bits_allocated_type;
        using mask_scene_id_type = base_traits::mask_allocated_type;

        using bits_meta_type = base_traits::bits_meta_type;
    };

    /**
     * Todos estos son identificadores. Realmente son un número de tipo size_t (unsigned long long int)
     * Lo único que tienen especial es que guardan en algunos de sus bits información acerca de la escena a la que pertenecen o si son validos
     * realmente no hace falta comprender nada de esto, pues se tratan como un identificador opaco de cara a los juegos y a las capas externas del motor.
     * Ver tasy_rendering_backend_ogre para las funciones que los tratan y será más probable que useis.
     */
    using light_id_t = identifier<std::size_t, identifier_traits, validity_traits, scene_id_trait>; 
    using node_id_t = identifier<std::size_t, identifier_traits, validity_traits, scene_id_trait>;
    using scene_id_t = uint8_t;
    using camera_id_t = identifier<std::size_t,identifier_traits, validity_traits, scene_id_trait>;

    using scene = scene_id_t;

    /**
     * TODO: habría que remplazar este vector 3 por el propio del motor. En tasy_utility/src/hamilton/tasy_vec.hpp
     */
    //typedef Ogre::Vector3 vec3;
}