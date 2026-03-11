#include "tasy_audio.hpp"
#include "../tasy_utility/tasy_error.hpp"
#include <iostream>

namespace tasy{
    audio::audio(){
        root = "./assets/";
        init();
    }

    audio::~audio(){
        close();
    }

    /*
    Create and init the system
    */
    bool audio::init(){
        if (FMOD::System_Create(&system) != FMOD_OK) {
            std::cerr << "[tasy_audio] FMOD::System_Create failed\n";
            return false;
        }
                
    
        if (system->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
            std::cerr << "[tasy_audio] system->init failed\n";
            return false;
        }  
    
        return true;
    }

    /*
    * Close and free the system
    */
    void audio::close(){

        if (system){
            system->close();
            system->release();
            system = nullptr;
        }
    }

    void audio::update()
    {
        tasy::unimplemented_fail("tasy_audio Update not implemented");
        /*
        Hay que crear un Update
        Este update se encargará de las siguientes cosas:
        - Actualizar Streams (Si es que al final los usamos)
        - Actualizar 3D
        - Procesar Buffers
        - Liberar sonidos

        Este deberia ser llamado por el bucle principal del motor diria
    */
    }

    /*
    * Play a sound that is must be loaded before whith create_sound
    */
    bool audio::play_sound(const std::string& key, bool loop){

        if (!system) return false;

        FMOD::Channel* channel;
        (void)channel;

        //play sound
        if(sounds.contains(key))
            system->playSound(sounds[key], nullptr, loop, &channel);
        else
        {
            std::cerr << "Sound " + key + " not saved\n";
            return false;
        }
            
        return true;
    }


    /*
    * Create/Load and save a new sound
    */
    void audio::create_sound(const std::string& key){

        if (!system) return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same

        //Load the sound
        //Construction of the path -> root + key
        if (system->createSound((root + key).c_str(), FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
        {
            std::cerr << "Sound not finded\n";
            std::cerr << "Route: " + root + key + "\n";
            return;
        }

        //save the sound
        //The key is the name of the sound without the extension
        sounds.emplace(key.substr(0, key.size() - 4), sound);
    }
}