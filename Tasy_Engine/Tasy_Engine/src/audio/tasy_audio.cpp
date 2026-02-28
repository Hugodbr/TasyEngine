#include "tasy_audio.hpp"
#include <iostream>

namespace tasy{
    TasyAudio::TasyAudio(){
        root = "";
        back = ".wav";
        init();
    }

    TasyAudio::~TasyAudio(){
        close();
    }

        /*
        Create and init the system
        */
    bool TasyAudio::init(){
        if (FMOD::System_Create(&system) != FMOD_OK)
                return false;
    
            if (system->init(512,  FMOD_INIT_NORMAL, nullptr) != FMOD_OK)
                return false;
    
        return true;
    }

    void TasyAudio::close(){

        if (system){
            system->close();
            //system->release();
            system = nullptr;
        }
    }

    bool TasyAudio::playSound(const std::string& path){

        if (!system) return false;

        FMOD::Channel* channel;
        (void)channel;

        //play sound
        if(sounds.contains(path))
            system->playSound(sounds[path], nullptr, false, &channel);
        else
        {
            std::cout << "Sound not saved\n";
            return false;
        }
            

        return true;
    }

    void TasyAudio::createSound(const std::string& r, const std::string& key){

        if (!system) return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same

        //Load the sound
        //Construction of the path -> root + key + back
        if (system->createSound((r + key + back).c_str(), FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
        {
            std::cout << "Sound do not loaded\n";
            std::cout << "Route: " + r + key + back + "\n";
            return;
        }

        //save the sound
        //The key is the name of the sound
        sounds.emplace(key, sound);
    }
}