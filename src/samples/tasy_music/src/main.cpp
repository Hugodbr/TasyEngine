#include <iostream>
#include <chrono>
#include <thread>
#include <filesystem>


#include "tasy_audio.hpp"

int main()
{
    tasy::audio audio = tasy::audio();

    std::cout << std::filesystem::current_path() << std::endl;

    // XXX: commented for compilation. `tasy::audio::create_sound` does not exist.
    //audio.create_sound("sound.wav");
    //audio.create_sound("Musica.mp3");

    // @ChichoRD has commented this out to compile, the function needs a `tasy::entity`
    // audio.play_sound("sound", false);
    std::this_thread::sleep_for(std::chrono::seconds(3));   //Is necesary wait until the audio sound for close everything
    
    // @ChichoRD has commented this out to compile, the function needs a `tasy::entity`
    // audio.play_sound("Musica", false);
    std::this_thread::sleep_for(std::chrono::seconds(15));   //Is necesary wait until the audio sound for close everything

    audio.close();
    
    return 0;
}