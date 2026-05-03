#ifndef TASY_CAMERA 
#define TASY_CAMERA

#include "../tasy_rendering_types.hpp"

namespace tasy{
    // FIXME: Define camera_id_t here, instead of grabbing the definition from the parent directory
    using camera_id_t = rendering_scene_object_identifier;
    struct camera {
        /**
         * Stores the unique identifier of the camera this entity holds. This should never be changed manually
         */
        camera_id_t camera_id;
        float fov;
		//Distance from the camera to the near plane of the view frustum. Objects closer than this distance will not be rendered.
        float near_plane_distance;
		//Distance from the camera to the far plane of the view frustum. Objects farther than this distance will not be rendered.
		float far_plane_distance;
		//Total angle of view of the camera, in degrees. This is the angle between the left and right planes of the camera's frustum.
    };

    struct camera_descriptor {
        float fov;
        float near_plane_distance;
        float far_plane_distance;
    };

    inline constexpr camera make_camera_default() {
        camera cam{};
        cam.far_plane_distance = 100000;
        cam.near_plane_distance = 0.1f;
        cam.fov = 90;
        return cam;
    }
    inline constexpr camera_descriptor make_camera_descriptor_default() {
        camera_descriptor cam{};
        cam.far_plane_distance = 100000;
        cam.near_plane_distance = 0.1f;
        cam.fov = 90;
        return cam;
    }
}

#endif