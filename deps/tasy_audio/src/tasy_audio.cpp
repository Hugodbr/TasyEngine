#include "tasy_audio.hpp"

#include <fmod.hpp>
#include <iostream>
namespace tasy{
TasyAudio::TasyAudio(){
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

    FMOD::Sound* sound;
    FMOD::Channel* channel;
    (void)channel;

    //Load the sound
    if (system->createSound(path.c_str(), FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
    {
        std::cout << "Sound do not loaded\n";
        return false;
    }

    //play sound
    //system->playSound(sound, nullptr, false, &channel);

    return true;
}
}