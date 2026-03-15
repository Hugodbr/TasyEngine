#include "tasy_audio.hpp"
#include "../tasy_utility/tasy_error.hpp"
#include <iostream>

namespace tasy{

    audio::audio(){
        root = "./assets/";
        init();
    }

    audio::~audio(){
        close();
    }

    bool audio::init(){
        if (FMOD::System_Create(&system) != FMOD_OK) {
            std::cerr << "[tasy_audio] FMOD::System_Create failed\n";
            return false;
        }
                
    
        if (system->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
            std::cerr << "[tasy_audio] system->init failed\n";
            return false;
        }  
    
        return true;
    }

    void audio::close(){

        if (system){
            system->close();
            system->release();
            system = nullptr;
        }
    }

    void audio::update()
    {
        tasy::unimplemented_fail("tasy_audio Update not implemented");
        /*
        Hay que crear un Update
        Este update se encargar� de las siguientes cosas:
        - Actualizar Streams (Si es que al final los usamos)
        - Actualizar 3D
        - Procesar Buffers
        - Liberar sonidos

        Este deberia ser llamado por el bucle principal del motor diria
    */
    }


#pragma region Events

    void audio::load_event(const std::string& event_name)
    {
        tasy::unimplemented_fail("tasy_audio Update not implemented");
    }

    void audio::play_event(const std::string& event_name)
    {
        tasy::unimplemented_fail("tasy_audio play_event not implemented");
    }

    void audio::stop_event(const std::string& event_name, bool b_immediate)
    {
        tasy::unimplemented_fail("tasy_audio stop_event not implemented");
    }

    void audio::get_event_parameter(const std::string& event_name, const std::string& event_parameter, float* parameter)
    {
        tasy::unimplemented_fail("tasy_audio get_event_parameter not implemented");
    }

    void audio::set_event_parameter(const std::string& event_name, const std::string& parameter_name, float f_value)
    {
        tasy::unimplemented_fail("tasy_audio set_event_parameter not implemented");
    }

    bool audio::is_event_playing(const std::string& event_name) const
    {
        tasy::unimplemented_fail("tasy_audio is_event_playing not implemented");
        return false;
    }

#pragma endregion

#pragma region Sounds

    void audio::load_sound(const std::string& key) {

        if (!system) return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same

        //Load the sound
        //Construction of the path -> root + key
        if (system->createSound((root + key).c_str(), FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
        {
            std::cerr << "Sound not finded\n";
            std::cerr << "Route: " + root + key + "\n";
            return;
        }

        //save the sound
        //The key is the name of the sound without the extension
        sound_map.emplace(key.substr(0, key.size() - 4), sound);
    }

    void audio::un_load_sound(const std::string& sound_Name)
    {
        tasy::unimplemented_fail("tasy_audio un_load_sound not implemented");
    }

    bool audio::play_sound(const std::string& key, bool loop) {

        if (!system) return false;

        FMOD::Channel* channel;
        (void)channel;

        //play sound
        if (sound_map.contains(key))
            system->playSound(sound_map[key], nullptr, loop, &channel);
        else
        {
            std::cerr << "Sound " + key + " not saved\n";
            return false;
        }

        return true;
    }

#pragma endregion

#pragma region Channels

    void audio::stop_channel(int num_channel_ID)
    {
        tasy::unimplemented_fail("tasy_audio stop_channel not implemented");
    }

    void audio::stop_all_channels()
    {
        tasy::unimplemented_fail("tasy_audio stop_all_channels not implemented");
    }

    void audio::set_channel_3d_position(int num_channel_ID)
    {
        tasy::unimplemented_fail("tasy_audio set_channel_3d_position not implemented");
    }

    void audio::set_channel_volume(int num_channel_ID, float f_volume_dB)
    {
        tasy::unimplemented_fail("tasy_audio set_channel_volume not implemented");
    }

    bool audio::is_playing(int num_channel_ID) const
    {
        tasy::unimplemented_fail("tasy_audio is_playing not implemented");
        return false;
    }

#pragma endregion

    void audio::set_3d_listener_and_orientation()
    {
        tasy::unimplemented_fail("tasy_audio set_3d_listener_and_orientation not implemented");
    }

    float audio::db_to_volume(float db)
    {
        tasy::unimplemented_fail("tasy_audio db_to_volume not implemented");
        return 0.0f;
    }

    float audio::volume_to_db(float volume)
    {
        tasy::unimplemented_fail("tasy_audio volumen_to_db not implemented");
        return 0.0f;
    }
}