#ifndef TASY_ORIENTATION
#define TASY_ORIENTATION

#include "hamilton/tasy_quaternion.hpp"

namespace tasy{
    // TODO: maybe `using orientation = quaternion_f32;`
    struct [[deprecated("Move to tasy_physics or tasy_component")]] orientation {
        quaternion_f32 orientation;
    };
}

#endif