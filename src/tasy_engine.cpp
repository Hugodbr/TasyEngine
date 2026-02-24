#include "tasy_engine.hpp"

namespace tasy{
    void Engine::init(){
        // engine_rendering = tasy::rendering_backend_ogre{};
        // engine_audio = tasy::Audio{};

        engine_rendering.init_ogre();
        engine_audio.init();
    }
    bool Engine::update(){
        return false;
    }
    void Engine::cleanup(){
        engine_rendering.end_ogre();
        engine_audio.close();
    }
    void Engine::ecs_to_rendering_data_pass(){

    }
}