#pragma once

#include <cstddef>
#include <tasy_identifier.hpp>
#include <Ogre.h>
namespace tasy{
    using node_id_t = identifier<std::size_t, identifier_traits, validity_traits>;
    using scene_id_t = identifier<std::size_t, identifier_traits, validity_traits>;
    using camera_id_t = identifier<std::size_t,identifier_traits, validity_traits>;

    using node = node_id_t::value_type;
    using scene = scene_id_t::value_type;
    using camera = camera_id_t::value_type;
    typedef Ogre::Vector3 vec3;
}