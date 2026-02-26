#include <iostream>
#include <tasy_audio.hpp>
#include <chrono>
#include <thread>

int main()
{
    
    tasy::TasyAudio audio = tasy::TasyAudio();
    audio.createSound("hola");
    audio.playSound("hola");
    std::this_thread::sleep_for(std::chrono::seconds(3));   //Is necesary wait until the audio sound for close everything

    audio.close();
    
    return 0;
}