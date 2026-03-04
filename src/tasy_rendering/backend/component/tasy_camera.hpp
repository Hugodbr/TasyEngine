#ifndef TASY_CAMERA 
#define TASY_CAMERA

#include "../tasy_rendering_types.hpp"

namespace tasy{
struct [[deprecated("Define camera_id_t here, instead of grabbing the definition from the parent directory")]] camera{
    /**
     * Stores the unique identifier of the camera this entity holds. 
     */
    camera_id_t camera_id;
};
}

#endif