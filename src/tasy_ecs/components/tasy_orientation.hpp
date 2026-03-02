#ifndef TASY_ORIENTATION
#define TASY_ORIENTATION

#include "hamilton/tasy_quaternion.hpp"

namespace tasy{
    struct orientation{
        quaternion_f32 orientation;
    };
}

#endif