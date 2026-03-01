#pragma once
#include "fmod/api/core/inc/fmod.hpp"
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

    /*
        Hay que crear un Update
        Este update se encargará de las siguientes cosas:
        - Actualizar Streams (Si es que al final los usamos)
        - Actualizar 3D
        - Procesar Buffers
        - Liberar sonidos

        Este deberia ser llamado por el bucle principal del motor diria
    */

    bool playSound(const std::string& path);

    void createSound(const std::string& r, const std::string& path);

    //Load the sound While playing
    //Todavia no se si estos sonidos se pueden guardar como los que se cargan desde el inicio
    //Se crean con el createSound de Fmod también asi que es muy posible que si
    //bool loadSound(std::string path, bool stream = false);
};
}