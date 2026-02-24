#pragma once
#include <tasy_audio.hpp>
#include <tasy_rendering_backend_ogre.hpp>

namespace tasy {

    struct Engine {
        void init();
        bool update();
        void cleanup();


        private:
        tasy::rendering_backend_ogre engine_rendering;
        tasy::TasyAudio engine_audio;
        /**
         * This method is responsible for copying all info that has changed in the engine since the last frame to the rendering process
         * (Pass all the positions and orientations back to ogre)
         */
        void ecs_to_rendering_data_pass();
    };
}