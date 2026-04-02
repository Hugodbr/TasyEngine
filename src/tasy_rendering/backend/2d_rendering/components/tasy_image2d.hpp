#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>
#include <tasy_inplace_string.hpp>
#include "../../tasy_rendering_types.hpp"

namespace tasy{
    using image_id = rendering_scene_object_identifier;
    struct image2d{
        static inline constexpr std::size_t name_capacity = 22;
        tasy::inplace_string<name_capacity> name;
        bool visible = false;
        image_id id;
    };
}

#endif