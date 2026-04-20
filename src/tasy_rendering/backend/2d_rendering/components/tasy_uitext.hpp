#pragma once
#include <tasy_inplace_string.hpp>
#include <hamilton/tasy_vec.hpp>

#include "../../tasy_rendering_types.hpp"

namespace tasy{
    using text_id = rendering_scene_object_identifier;
    struct uitext {
        static constexpr int text_max_length = 32;
        inplace_string<text_max_length> text;
        inplace_string<text_max_length> font_path;
        float char_size;
        tasy::vec4_f32 text_colour;        
        bool visible;
        //USO INTERNO, NO MODIFICAR
        text_id id;
    };
}