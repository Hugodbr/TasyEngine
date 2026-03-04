#ifndef TASY_CAMERA 
#define TASY_CAMERA

#include "../tasy_rendering_types.hpp"

namespace tasy{
    // FIXME: Define camera_id_t here, instead of grabbing the definition from the parent directory
    using camera_id_t = uint32_t;
    /**
     * Stores the unique identifier of the camera this entity holds. 
     */
    camera_id_t camera_id;
};
}

#endif