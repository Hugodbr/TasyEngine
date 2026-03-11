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

    /*
        Hay que crear un Update
        Este update se encargará de las siguientes cosas:
        - Actualizar Streams (Si es que al final los usamos)
        - Actualizar 3D
        - Procesar Buffers
        - Liberar sonidos

        Este deberia ser llamado por el bucle principal del motor diria
    */

    /*
    * The key is the name of the sound without the extension
    */
    bool play_sound(const std::string& key);

    void create_sound(const std::string& path);
};
}