#include "tasy_audio.hpp"
#include <fmod.hpp>
#include <iostream>
#include <thread>
#include <chrono>

void my_awesome_fmod_function(void) {
    
    //This elements are necesary to hear something
    FMOD::System* system = nullptr;
    FMOD::Sound* sound = nullptr;
    FMOD::Channel* channel = nullptr;

    //Create the system
    FMOD::System_Create(&system);
    system->init(512, FMOD_INIT_NORMAL, nullptr);

    //Load the sound
    if (system->createSound("hola.wav", FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
    {
        std::cout << "Sound do not loaded\n";
    }

    //play sound
    system->playSound(sound, nullptr, false, &channel);

    std::cout << "Playing sound...\n";

    //Undo everything after wait 3 seconds
    std::this_thread::sleep_for(std::chrono::seconds(3));

    sound->release();
    system->close();
    system->release();
}