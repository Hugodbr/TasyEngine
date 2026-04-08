#ifndef TASY_ORIENTATION
#define TASY_ORIENTATION

#include <hamilton/tasy_quaternion.hpp>

namespace tasy{
    // TODO: maybe `using orientation = quaternion_f32;`
    // FIXME: Move to tasy_physics, tasy_component or tasy_rendering
    struct orientation {
        quaternion_f32 ori;
    };

    inline constexpr orientation make_orientation_default() {
        return orientation{
            .ori = quaternion_f32::identity
        };
    }
}

#endif
