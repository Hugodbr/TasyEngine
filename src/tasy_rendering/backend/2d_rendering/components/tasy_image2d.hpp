#ifndef TASY_IMAGE2D
#define TASY_IMAGE2D

#include <hamilton/tasy_vec.hpp>
#include <tasy_inplace_string.hpp>

// BUG: should not do this
#include "../../tasy_rendering_types.hpp"

namespace tasy {
    using image_id = rendering_scene_object_identifier;
    static inline constexpr std::size_t image_name_capacity = 31;
    struct image2d{
        tasy::inplace_string<image_name_capacity> name;
        bool visible;
        image_id id;
    };

    struct image_descriptor {
        tasy::inplace_string<image_name_capacity> image_path;
        bool visible;
    };
    inline constexpr image_descriptor make_image_descriptor_visible(const std::string_view image_path) {
        return image_descriptor{
            .image_path = tasy::inplace_string<image_name_capacity>{image_path},
            .visible = true
        };
    }
    inline constexpr image_descriptor make_image_descriptor_invisible(const std::string_view image_path) {
        return image_descriptor{
            .image_path = tasy::inplace_string<image_name_capacity>{image_path},
            .visible = false
        };
    }
}

#endif