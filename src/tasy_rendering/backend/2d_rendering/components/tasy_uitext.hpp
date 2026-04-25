#pragma once
#include <tasy_inplace_string.hpp>
#include <hamilton/tasy_vec.hpp>

#include "../../tasy_rendering_types.hpp"

namespace tasy{
    using text_id = rendering_scene_object_identifier;
    static inline constexpr std::size_t uitext_max_length = 31;
    struct uitext {
        tasy::vec4_f32 color;
        float font_size;
        //USO INTERNO, NO MODIFICAR
        text_id id;
        inplace_string<uitext_max_length> text;
        inplace_string<uitext_max_length> font_path;
        
        bool visible;
    };

    struct uitext_descriptor {
        tasy::vec4_f32 color;
        float font_size;
        inplace_string<uitext_max_length> text;
        inplace_string<uitext_max_length> font_path;
        bool visible;
    };
    inline constexpr uitext_descriptor make_uitext_descriptor(
        const tasy::vec4_f32 &color, float font_size, const std::string_view text, const std::string_view font_path, bool visible
    ) {
        return uitext_descriptor{
            .color = color,
            .font_size = font_size,
            .text = text,
            .font_path = font_path,
            .visible = visible
        };
    }
}