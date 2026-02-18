#pragma once
#include <string>
#include <fmod.hpp>

class TasyAudio
{

private:
    FMOD::System* system;

public:

    TasyAudio();
    ~TasyAudio();

    bool init();
    void close();

    bool playSound(const std::string& path);
};
