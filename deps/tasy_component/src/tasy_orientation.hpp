#ifndef TASY_ORIENTATION
#define TASY_ORIENTATION

#include <tasy_quaternion.hpp>

namespace tasy{
    struct orientation{
        quaternion_f32 orientation;
    };
}

#endif