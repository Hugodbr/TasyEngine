#pragma once
#include <fmod.hpp>
#include <string>
#include <unordered_map>

namespace tasy{
class TasyAudio
{

private:
    // FIXME: RAII!
    FMOD::System* system;
    std::unordered_map <std::string, FMOD::Sound*> sounds;   //map of the sounds that are being used in the game
    std::string root;   //Root for the paths of the sounds
    std::string back;   //extension of the file

public:

    TasyAudio();
    ~TasyAudio();

    bool init();
    void close();

    bool playSound(const std::string& path);

    void createSound(const std::string& path);
};
}