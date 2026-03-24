#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>
#include "../../tasy_rendering_types.hpp"

namespace tasy{
    using image_id = rendering_scene_object_identifier;
    struct image2d{
        static const size_t name_size = 32;
        char name[name_size];
        bool visible = false;
        image_id id;
    };
}

#endif