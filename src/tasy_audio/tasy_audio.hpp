#pragma once
#include <fmod.hpp>
#include <string>
#include <unordered_map>

namespace tasy{
class audio
{

private:
    // FIXME: RAII!
    FMOD::System* system;
    std::unordered_map <std::string, FMOD::Sound*> sounds;   //map of the sounds that are being used in the game
    std::string root;   //Root for the paths of the sounds

public:

    audio();
    ~audio();

    bool init();
    void close();

    void update();

    /*
    * The key is the name of the sound without the extension
    */
    bool play_sound(const std::string& key, bool loop);

    void create_sound(const std::string& path);
};
}