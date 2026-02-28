#pragma once

#include <cstddef>
#include "../src/core/tasy_identifier.hpp"
#include <Ogre.h>
namespace tasy{
    template <typename I>
    struct scene_id_trait : public identifier_traits_push_meta_t<identifier_traits<I>, 6ull> {
        using base_traits = identifier_traits_push_meta_t<identifier_traits<I>, 6ull>;
        
        using offset_scene_id_type = base_traits::offset_allocated_type;
        using bits_scene_id_type = base_traits::bits_allocated_type;
        using mask_scene_id_type = base_traits::mask_allocated_type;

        using bits_meta_type = base_traits::bits_meta_type;
    };

    using light_id_t = identifier<std::size_t, identifier_traits, validity_traits, scene_id_trait>; 
    using node_id_t = identifier<std::size_t, identifier_traits, validity_traits, scene_id_trait>;
    using scene_id_t = uint8_t;
    using camera_id_t = identifier<std::size_t,identifier_traits, validity_traits, scene_id_trait>;

    using scene = scene_id_t;

    typedef Ogre::Vector3 vec3;
}