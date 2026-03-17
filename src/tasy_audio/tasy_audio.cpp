#include "tasy_audio.hpp"
#include <components/tasy_position.hpp>
#include <tasy_error.hpp>
#include <iostream>
#include <vector>
#include <filesystem>

namespace tasy {

    audio::audio() {
        root = "./assets/";

        system = nullptr;
        S_system = nullptr;
        ecs = nullptr;
        next_channel_ID = 0;
    }

    audio::~audio() {
        close();
    }

   
    bool audio::init(tasy::ecs& e) {

        ecs = &e;


        if (FMOD::System_Create(&system) != FMOD_OK) {
            std::cerr << "[tasy_audio] FMOD::System_Create failed\n";
            return false;
        }

        if (system->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
            std::cerr << "[tasy_audio] system->init failed\n";
            return false;
        }

        if (FMOD::Studio::System::create(&S_system) != FMOD_OK) {
            std::cerr << "[tasy_audio] FMOD::System::create failed\n";
            return false;
        }
       
        S_system->getCoreSystem(&system);

        if (S_system->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, NULL) != FMOD_OK) {

            std::cerr << "[tasy_audio] S_system->initialize failed\n";
            return false;
        }

        return true;
    }

    
    void audio::close() {

        if (system) {

            // Free all the channels
            stop_all_channels();

            // Free all the sounds
            unload_all_sounds();

            // Free all the events
            stop_all_events();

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
        //TODO a lo mejor esto también debería estar en un componente
        auto bank = m_banks.find(bank_name);

        if (bank == m_banks.end())  //The bank dont exist
            return;

        FMOD::Studio::Bank* fmod_bank;
        S_system->loadBankFile(bank_name.c_str(), bank_flags_to_fmod(flags), &fmod_bank);

        if (fmod_bank) {
            m_banks[bank_name] = fmod_bank;
        }
    }

    void audio::load_event(const std::string& event_name)
    {
        auto event = m_events.find(event_name);

        if (event == m_events.end())
            return;

        FMOD::Studio::EventDescription* event_description = NULL;

        S_system->getEvent(event_name.c_str(), &event_description);

        if (event_description) {
            FMOD::Studio::EventInstance* event_instance = NULL;
            event_description->createInstance(&event_instance);

            if (event_instance)
                m_events[event_name] = event_instance;
        }
    }

    void audio::play_event(const std::string& event_name)
    {
        auto event = m_events.find(event_name);

        //Se podría hacer que si no está que lo cargue ahora pero no estoy segura de si es buena idea
        if (event == m_events.end())
            return;

        event->second->start();
    }

    void audio::stop_event(const std::string& event_name, bool b_immediate)
    {
        //Esto debería venirnos del componente
        //No se si deberíamos diferenciar los componentes de sonidos estándar y de eventos
        //TODO
        auto event = m_events.find(event_name);
        if (event == m_events.end())
            return;

        //Esto es para el salto si se espera al punto o va directamente
        FMOD_STUDIO_STOP_MODE e_mode;
        e_mode = b_immediate ? FMOD_STUDIO_STOP_IMMEDIATE : FMOD_STUDIO_STOP_ALLOWFADEOUT;
        event->second->stop(e_mode);
    }

    void audio::get_event_parameter(const std::string& event_name, const std::string& event_parameter, float* parameter)
    {
        //TODO de nuevo la misma duda de los componentes
        //Diria que esto esta mal hay que revisarlo cuando haga el testeo

        auto event = m_events.find(event_name);
        if (event == m_events.end())
            return;

        event->second->getParameterByName(event_parameter.c_str(), parameter);
    }

    void audio::set_event_parameter(const std::string& event_name, const std::string& parameter_name, float* f_value)
    {
        auto event = m_events.find(event_name);
        if (event == m_events.end())
            return;

        event->second->getParameterByName(parameter_name.c_str(), f_value);
    }

    bool audio::is_event_playing(const std::string& event_name) const
    {
        auto event = m_events.find(event_name);
        if (event == m_events.end())
            return false;

        //FMOD_STUDIO_PLAYBACK_STATE* state = NULL;
        //TODO
        //if (event->second->getPlaybackState(state) == FMOD_STUDIO_PLAYBACK_PLAYING)
        //    return true;

        return false;
    }

    void audio::stop_all_events()
    {
        for (auto it = m_events.begin(), it_end = m_events.end(); it != it_end; it++)
            it->second->stop(FMOD_STUDIO_STOP_IMMEDIATE);
            
        m_events.clear();
    }

#pragma endregion

#pragma region Sounds

    void audio::load_all_sounds()
    {
        //Load all the sounds
        auto view = ecs->zawarudo.iter<speaker>(ecs->get_engine_cmp_id(ecs::SPEAKER_CMP_ID));

        for (auto [entID, speaker] : view)
        {
            load_sound(speaker);
        }
    }

    void audio::load_sound(const speaker& spk) {

        if (!system) return;

        //If is already loaded, return
        if (m_sounds.contains(spk.sound_name))
            return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same
        FMOD_MODE sound_mode = FMOD_DEFAULT;
        sound_mode |= spk.threeD ? FMOD_3D : FMOD_2D;
        sound_mode |= spk.loop ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;

        // TODO Esto por ahora lo dejo comentado
        //eMode |= bStream ? FMOD_CREATESTREAM : FMOD_CREATECOMPRESSEDSAMPLE;

        //Load the sound
        // TODO Cargamos todos los audios como 3D es cambiar el mode
        //Construction of the path -> root + key
        if (system->createSound((root + spk.sound_name).c_str(), sound_mode, nullptr, &sound) != FMOD_OK)
        {
            std::cerr << "Sound not finded\n";
            std::cerr << "Route: " + root + spk.sound_name + "\n";
            std::cout << "Working dir: " << std::filesystem::current_path() << std::endl;
            return;
        }

        //save the sound
        //The key is the name of the sound without the extension
        m_sounds.emplace(spk.sound_name, sound);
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

    bool audio::play_sound(tasy::entity ent_ID) {

        auto& spk = ecs->zawarudo.find<speaker>(ecs->get_engine_cmp_id(ecs::SPEAKER_CMP_ID), ent_ID);

        if (!system) return false;

        int num_channel_ID = next_channel_ID++;
        auto sound = m_sounds.find(spk.sound_name);

        if (sound == m_sounds.end()) {  //Sound not finded

            std::cerr << "Sound " + std::string (spk.sound_name) + " not saved\n";
            return false;
        }

        FMOD::Channel* channel = nullptr;
        (void)channel;

        system->playSound(m_sounds[spk.sound_name], nullptr, spk.mute, &channel);

        channel->setVolume(spk.volumen);

        if (spk.threeD) {

            FMOD_MODE curr_mode;
            sound->second->getMode(&curr_mode);

            //If the sound is 3D
            if (curr_mode & FMOD_3D) {

                auto& ent_pos = ecs->zawarudo.find<position>(ecs->get_engine_cmp_id(ecs::POSITION_CMP_ID), ent_ID);

                FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);
                channel->set3DAttributes(&pos, nullptr);

                //Esto deberíamos cogerlo del componente tambien
                channel->setVolume(db_to_volume(spk.volumen));
                channel->setPaused(false);

                m_channels[num_channel_ID] = channel;
            }
        }

        return true;
    }

    void audio::unload_all_sounds()
    {
        for (auto it = m_sounds.begin(), it_end = m_sounds.end(); it != it_end; it++)
            unload_sound(it->first);

        m_sounds.clear();
    }

#pragma endregion

#pragma region Channels

    void audio::stop_channel(int num_channel_ID)
    {
        auto channel = m_channels.find(num_channel_ID);
        if (channel == m_channels.end())    //The channel dont exist
            return;

        bool playing = false;

        if (channel->second) {
            channel->second->isPlaying(&playing);

            if (playing)
                channel->second->stop();
        }

        m_channels.erase(channel);
    }

    void audio::stop_all_channels()
    {
        for (auto& [id, channel] : m_channels)
        {
            if (channel)
                channel->stop();
        }

        m_channels.clear();
    }

    void audio::set_channel_3d_position(int num_channel_ID, int ent_ID)
    {
        auto channel = m_channels.find(num_channel_ID);

        if (channel == m_channels.end()) //The channel dont exist
            return;

        auto& ent_pos = ecs->zawarudo.find<position>(ecs->get_engine_cmp_id(ecs::POSITION_CMP_ID), ent_ID);

        FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);

        channel->second->set3DAttributes(&pos, NULL);
    }

    void audio::set_channel_volume(int num_channel_ID, int entID)
    {
        auto& spk = ecs->zawarudo.find<speaker>(ecs->get_engine_cmp_id(ecs::SPEAKER_CMP_ID), entID);

        auto channel = m_channels.find(num_channel_ID);

        if (channel == m_channels.end())    //The channel dont exist
            return;

        channel->second->setVolume(db_to_volume(spk.volumen));
    }

    bool audio::is_playing(int num_channel_ID) const
    {
        (void)num_channel_ID;
        //tasy::unimplemented_fail("tasy_audio is_playing not implemented");
        return false;
    }
    
#pragma endregion

    void audio::set_3d_listener_and_orientation()
    {
        tasy::unimplemented_fail("tasy_audio set_3d_listener_and_orientation not implemented");
    }

    float audio::db_to_volume(float db)
    {
        return powf(10.0f, 0.05f * db);
    }

    float audio::volume_to_db(float volume)
    {
        return 20.0f * log10f(volume);
    }

    FMOD_VECTOR audio::vector_to_Fmod(const tasy::vec3<float>& vPosition)
    {
        FMOD_VECTOR fVec;
        fVec.x = vPosition.x();
        fVec.y = vPosition.y();
        fVec.z = vPosition.z();
        return fVec;
    }

    FMOD_STUDIO_LOAD_BANK_FLAGS audio::bank_flags_to_fmod(BANK_FLAGS flag)
    {
        (void)flag;
        switch (flag) {
        case BANK_FLAGS::BANK_NORMAL:
            return FMOD_STUDIO_LOAD_BANK_NORMAL;

        case BANK_FLAGS::BANK_NONBLOKING:
            return FMOD_STUDIO_LOAD_BANK_NONBLOCKING;

        case BANK_FLAGS::BANK_DECOMPRESS_SAMPLES:
            return FMOD_STUDIO_LOAD_BANK_DECOMPRESS_SAMPLES;

        case BANK_FLAGS::BANK_UNENCRYPTED:
            return FMOD_STUDIO_LOAD_BANK_UNENCRYPTED;

        default:
            //unreachable();
            return FMOD_STUDIO_LOAD_BANK_NORMAL;
        }
    }

    
}