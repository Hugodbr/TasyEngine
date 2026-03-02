#ifndef TASY_CAMERA 
#define TASY_CAMERA

#include <backends/tasy_rendering_types.hpp>

namespace tasy{
struct camera{
    /**
     * Stores the unique identifier of the camera this entity holds. 
     */
    camera_id_t camera_id;
};
}

#endif