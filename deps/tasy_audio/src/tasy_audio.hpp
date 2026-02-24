#pragma once
#include <string>
#include <fmod.hpp>

namespace tasy{
class TasyAudio
{

private:
    // FIXME: RAII!
    FMOD::System* system;

public:

    TasyAudio();
    ~TasyAudio();

    bool init();
    void close();

    bool playSound(const std::string& path);
};
}