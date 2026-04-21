#ifndef TASY_POSITION
#define TASY_POSITION

#include <hamilton/tasy_vec.hpp>

namespace tasy{
    struct position{
        vec3_f32 pos;
    };
    inline constexpr position make_position_default() {
        return position{ tasy::vec3_f32{0,0} };
    }
}

#endif