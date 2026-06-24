#pragma once

#include <cstddef>
#include <tasy_identifier.hpp>
#include <tasy_registrable.hpp>
#include <Ogre.h>

/**
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * IMPORTANT: is very possible you won't need this. tasy_rendering_backend_ogre.hpp uses these types and returns them when necessary.
 * For more information, look at tasy_rendering_backend_ogre.hpp to see the functions that the user will need,
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 * ------------------------------------------------------------------------------------------------------------------------------------------------------------------------
 */

namespace tasy{
    /**
     * Allows to give the scene a certain id. 
     * We can have a maximum of 2^6 = 64 scenes
     * To know which scene are we in we use tasy_rendering_backend_ogre:find_node_scene(node_id)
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
     * These are ids. A number of type size_t (unsigned long long int)
     * They save information about the scene and if they are valids or not. 
     * See tasy_rendering_backend_ogre to check the functions that use them
     */ 

	using rendering_scene_object_identifier = identifier<std::size_t, identifier_traits, validity_traits, scene_id_trait, registrable_traits>;

    using scene_id_t = uint8_t;

    using scene = scene_id_t;

}