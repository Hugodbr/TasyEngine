#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>
#include "../../tasy_rendering_types.hpp"

namespace tasy{
    using image_id = rendering_scene_object_identifier;
    struct image2d{
        char name[31];
        bool visible = false;
        image_id id;

        static const size_t name_size = 31;
    };
}

#endif