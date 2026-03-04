#include <iostream>
#include <chrono>
#include <thread>
#include <filesystem>


#include "tasy_audio.hpp"

int main()
{
    
    tasy::TasyAudio audio = tasy::TasyAudio();

    std::cout << std::filesystem::current_path() << std::endl;


    audio.createSound(
        "./assets/",
        "sound");
    audio.playSound("sound");
    std::this_thread::sleep_for(std::chrono::seconds(3));   //Is necesary wait until the audio sound for close everything

    audio.close();
    
    return 0;
}