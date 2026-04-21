#ifndef TASY_SCALE
#define TASY_SCALE

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    // TODO: maybe `using scale = vec3_f32;`
    // FIXME: Move to tasy_physics, tasy_component or tasy_rendering
    struct scale{
        vec3_f32 scale;
    };

    inline scale make_scale_default(){
        return scale{tasy::vec3_f32{1,1,1}};
    }
}

#endif