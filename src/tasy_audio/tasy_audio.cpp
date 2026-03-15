#include "tasy_audio.hpp"
#include "tasy_speaker.hpp"
#include <tasy_error.hpp>
#include <iostream>
#include <vector>

namespace tasy {

    audio::audio() {
        root = "./assets/";
    }

    audio::~audio() {
        close();
    }

   
    bool audio::init(ecs e) {

        ec = e;

        speaker_id = ec.zawarudo.allocate_component();
        ec.zawarudo.register_component(speaker_id);
        speaker_id = ec.zawarudo.get_registered_component(speaker_id).raw();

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

    
    void audio::close() {

        if (system) {

            // Free all the sounds
            for (auto it = m_sounds.begin(), it_end = m_sounds.end(); it != it_end; it++)
                unload_sound(it->first);


            system->close();
            system->release();
            system = nullptr;
        }
    }

    void audio::update()
    {
        /*
        Hay que crear un Update
        Este update se encargar  de las siguientes cosas:
        - Actualizar Streams (Si es que al final los usamos)
        - Actualizar 3D
        - Procesar Buffers
        - Liberar sonidos

        Este deberia ser llamado por el bucle principal del motor diria
        */


        std::vector<channel_map::iterator> channels_stopped;

        for (auto it = m_channels.begin(), it_end = m_channels.end(); it != it_end; ++it)
        {
            bool b_is_playing = false;
            it->second->isPlaying(&b_is_playing);
            if (!b_is_playing)
            {
                channels_stopped.push_back(it); //Channels to erase
            }
        }

        for (auto& it : channels_stopped)
        {
            m_channels.erase(it);
        }

        //Hacer alguna comprobación de que todo va bien por si acaso
    }

    

#pragma region Events

    void audio::load_bank(const std::string& bank_name, BANK_FLAGS flags)
    {

    }

    void audio::load_event(const std::string& event_name)
    {
        (void)event_name;
        tasy::unimplemented_fail("tasy_audio load_event not implemented");
    }

    void audio::play_event(const std::string& event_name)
    {
        (void)event_name;
        tasy::unimplemented_fail("tasy_audio play_event not implemented");
    }

    void audio::stop_event(const std::string& event_name, bool b_immediate)
    {
		(void)event_name;
		(void)b_immediate;
        tasy::unimplemented_fail("tasy_audio stop_event not implemented");
    }

    void audio::get_event_parameter(const std::string& event_name, const std::string& event_parameter, float* parameter)
    {
		(void)event_name;
		(void)event_parameter;
		(void)parameter;
        tasy::unimplemented_fail("tasy_audio get_event_parameter not implemented");
    }

    void audio::set_event_parameter(const std::string& event_name, const std::string& parameter_name, float f_value)
    {
		(void)event_name;
		(void)parameter_name;
        (void)f_value;
        tasy::unimplemented_fail("tasy_audio set_event_parameter not implemented");
    }

    bool audio::is_event_playing(const std::string& event_name) const
    {
		(void)event_name;
        tasy::unimplemented_fail("tasy_audio is_event_playing not implemented");
        return false;
    }

#pragma endregion

#pragma region Sounds

    void audio::load_sound(const std::string& key) {

        if (!system) return;

        //If is already loaded, return
        if (m_sounds.contains(key.substr(0, key.size() - 4)))
            return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same

        //Load the sound
        // TODO Cargamos todos los audios como 3D es cambiar el mode
        //Construction of the path -> root + key
        if (system->createSound((root + key).c_str(), FMOD_DEFAULT, nullptr, &sound) != FMOD_OK)
        {
            std::cerr << "Sound not finded\n";
            std::cerr << "Route: " + root + key + "\n";
            return;
        }

        //save the sound
        //The key is the name of the sound without the extension
        m_sounds.emplace(key.substr(0, key.size() - 4), sound);
    }

    void audio::unload_sound(const std::string& sound_name)
    {

        auto sound_to_free = m_sounds.find(sound_name);
        if (sound_to_free == m_sounds.end()) {
            std::cerr << "Sound " + sound_name + " not finded\n";
            return;
        }

        sound_to_free->second->release();
        m_sounds.erase(sound_to_free);
            
    }

    bool audio::play_sound(const int entID) {

        auto& spk = ec.zawarudo.find<speaker>(speaker_id, entID);

        if (!system) return false;

        int num_channel_ID = next_channel_ID++;
        auto sound = m_sounds.find(spk.sound_name);

        if (sound == m_sounds.end()) {  //Sound not finded

            std::cerr << "Sound " + std::string (spk.sound_name) + " not saved\n";
            return false;
        }

        FMOD::Channel* channel = nullptr;
        (void)channel;

        system->playSound(m_sounds[spk.sound_name], nullptr, spk.loop, &channel);

        if (spk.threeD) {

            FMOD_MODE curr_mode;
            sound->second->getMode(&curr_mode);

            //If the sound is 3D
            if (curr_mode & FMOD_3D) {
                unimplemented_fail("sound 3d not implemented");

                FMOD_VECTOR pos;
                channel->set3DAttributes(&pos, nullptr);

                //Esto deberíamos cogerlo del componente tambien
                float fVolumedB;
                channel->setVolume(db_to_volume(spk.volumen));
                channel->setPaused(false);

                m_channels[num_channel_ID] = channel;
            }
        }

        return true;
    }

#pragma endregion

#pragma region Channels

    void audio::stop_channel(int num_channel_ID)
    {
		(void)num_channel_ID;
        tasy::unimplemented_fail("tasy_audio stop_channel not implemented");
    }

    void audio::stop_all_channels()
    {
        tasy::unimplemented_fail("tasy_audio stop_all_channels not implemented");
    }

    void audio::set_channel_3d_position(int num_channel_ID)
    {
        auto channel = m_channels.find(num_channel_ID);

        if (channel == m_channels.end()) //The channel dont exist
            return;

        tasy::unimplemented_fail("tasy_audio set_channel_3d_position not implemented");

        //TODO el metodo vectorToFmod
        FMOD_VECTOR pos;

        channel->second->set3DAttributes(&pos, NULL);
    }

    void audio::set_channel_volume(int num_channel_ID)
    {
		(void)num_channel_ID;
		(void)f_volume_dB;
        tasy::unimplemented_fail("tasy_audio set_channel_volume not implemented");

        //El volumen debería ser cogido del componente speaker
        float f_volume_dB;

        auto channel = m_channels.find(num_channel_ID);

        if (channel == m_channels.end())    //The channel dont exist
            return;

        channel->second->setVolume(db_to_volume(f_volume_dB));
    }

    bool audio::is_playing(int num_channel_ID) const
    {
		(void)num_channel_ID;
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
		(void)db;
        tasy::unimplemented_fail("tasy_audio db_to_volume not implemented");
        return 0.0f;
    }

    float audio::volume_to_db(float volume)
    {
		(void)volume;
        tasy::unimplemented_fail("tasy_audio volumen_to_db not implemented");
        return 0.0f;
    }

    FMOD_VECTOR audio::VectorToFmod(const tasy::vec3<float>& vPosition)
    {
        unimplemented_fail("tasy_audio VectorToFmod not implemented");
        return FMOD_VECTOR();
    }
}