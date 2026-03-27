#include "tasy_audio.hpp"
#include <tasy_position.hpp>
#include <tasy_error.hpp>
#include <iostream>
#include <vector>
#include <filesystem>

namespace tasy {
    void audio::init() {
        FMOD::System *fmod{nullptr};
        if (FMOD::System_Create(&fmod) != FMOD_OK) tasy_unlikely {
            tasy::debugbreak_fail_message("[tasy_audio] FMOD::System_Create failed");
        }
        system.reset(fmod);

        if (fmod->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
            tasy::debugbreak_fail_message("[tasy_audio] fmod->init failed");
        }

        FMOD::Studio::System *studio{nullptr};
        if (FMOD::Studio::System::create(&studio) != FMOD_OK) {
            tasy::debugbreak_fail_message("[tasy_audio] FMOD::System::create failed");
        }


        S_system.reset(studio);
        S_system->getCoreSystem(&fmod);
        system.reset(fmod);
        if (S_system->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, NULL) != FMOD_OK) {
            tasy::debugbreak_fail_message("[tasy_audio] S_system->initialize failed");
        }
    }
    
    void audio::close() {
        if (system) tasy_likely {

            // Free all the channels
            stop_all_channels();

            // Free all the sounds
            unload_all_sounds();

            // Free all the events
            stop_all_events();
        } else {
            tasy::debugbreak_fail_message("fatal error: called tasy::audio::close with null system");
        }
    }

    void audio::update()
    {
        S_system->update();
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
    }

#pragma region Events

    void audio::load_all_banks(const tasy::ecs &ecs)
    {
        //Load all the banks
        // NOTE: we do not mutate `tasy::bank` in this query. Therefore we ask for a `const tasy::bank&` instead of a tasy::bank&
        // NOTE: `tasy::bank` is a bit of a big structure (sizeof(tasy::bank) == 36). We ask for a `const tasy::bank&` instead of a copy `const tasy::bank`
        const auto view = ecs.iter_leading<const tasy::bank&>(ecs::BANK_CMP_ID);
        for (const auto [entID, bank] : view)
        {
            load_bank(bank.bank_name.data(), bank.bank_flag);
        }

        //Finally we need to load the Master:strings.bank
        FMOD::Studio::Bank* fmod_bank;
        if (S_system->loadBankFile((root + "Master.strings.bank").c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &fmod_bank) != FMOD_OK) tasy_unlikely {
            tasy::debugbreak_fail_message(
                "Bank not found\n"
                "Route: " + root + "Master.strings.bank"
            );
        }
        if (fmod_bank != nullptr) tasy_likely {
            m_banks["master_strings"].reset(fmod_bank);
        } else {
            tasy::debugbreak_fail_message("fatal error: FMOD::Studio::System::loadBankFile succeded but returned a nullptr bank");
        }
    }

    void audio::load_bank(const std::string &bank_name, tasy::BANK_FLAGS flags)
    {
        FMOD::Studio::Bank* fmod_bank;
        const std::string filepath{std::string{root}.append(bank_name)};
        if (S_system->loadBankFile(filepath.c_str(), bank_flags_to_fmod(flags), &fmod_bank) != FMOD_OK) {
            tasy::debugbreak_fail_message(
                "Bank not found\n"
            "Route: " + filepath
            );
        }

        if (fmod_bank != nullptr) tasy_likely {
            m_banks[bank_name].reset(fmod_bank);
        } else {
            tasy::debugbreak_fail_message("fatal error: FMOD::Studio::System::loadBankFile succeded but returned a nullptr bank");
        }

    }

    void audio::load_event(const std::string& event_name)
    {
        FMOD::Studio::EventDescription* event_description = NULL;

        if (S_system->getEvent(("event:/" + event_name).c_str(), &event_description) != FMOD_OK) {
            tasy::debugbreak_fail_message("Event not found");
        }
            

        if (event_description) {
            FMOD::Studio::EventInstance* event_instance = NULL;
            event_description->createInstance(&event_instance);

            if (event_instance)
                m_events[event_name].reset(event_instance);
        }
    }

    bool audio::play_event(const std::string& event_name)
    {
        auto event = m_events.find(event_name);

        if (event == m_events.end()) {
            load_event(event_name);
            event = m_events.find(event_name);
        }

        event->second->start();

        return true;
    }

    void audio::stop_event(const std::string& event_name)
    {
        auto event = m_events.find(event_name);
        if (event == m_events.end()) tasy_unlikely {
            // NOTE: consider strengthening the contracts of these functions.
            // This means that failing to do 'what these functions seem to want to do' should be a hard-failure/fatal error
            // This way, the caller has the security that if they call `stop_event`, it stops the event! Not 'ahh, maybe it stopped it, maybe not...'
            // tasy::debugbreak_fail_message("Event not found");
            return;
        }

        FMOD_STUDIO_STOP_MODE e_mode;
        e_mode = FMOD_STUDIO_STOP_ALLOWFADEOUT;
        event->second->stop(e_mode);
    }

    bool audio::get_event_parameter(const std::string& event_name, const std::string& event_parameter, float &parameter)
    {

        auto event = m_events.find(event_name);
        if (event == m_events.end()) tasy_unlikely {
            // tasy::debugbreak_fail_message("Event not found");
            
            return false;
        }

        event->second->getParameterByName(event_parameter.c_str(), &parameter);
        return true;
    }

    bool audio::set_event_parameter(const std::string& event_name, const std::string& parameter_name, float f_value)
    {
        auto event = m_events.find(event_name);
        if (event == m_events.end()) {
            // tasy::debugbreak_fail_message("Event not found");
            return false;
        }
        event->second->setParameterByName(parameter_name.c_str(), f_value);
        return true;
    }

    void audio::stop_all_events()
    {
        for (auto it = m_events.begin(), it_end = m_events.end(); it != it_end; it++)
            it->second->stop(FMOD_STUDIO_STOP_IMMEDIATE);
            
        m_events.clear();
    }

#pragma endregion

#pragma region Sounds

    void audio::load_all_sounds(const tasy::ecs &ecs)
    {
        //Load all the sounds
        const auto view = ecs.iter<const speaker&>(ecs::SPEAKER_CMP_ID);

        for (const auto [entID, speaker] : view)
        {
            load_sound(speaker);
        }
    }

    void audio::load_sound(const speaker& spk) {

        // NOTE: how on earth you load a sound without fmod? Why would you allow anyone to call this function without `system` initialized?
        // SEE: `<./tasy_audio.cpp:164>`
        if (!system) tasy_unlikely {
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::load_sound");
        }

        //If is already loaded, return
        if (m_sounds.contains(spk.sound_name.data()))
            return;

        FMOD::Sound* sound;

        //every sound come from the same place so the root of the path is everytime the same
        FMOD_MODE sound_mode = FMOD_DEFAULT;
        sound_mode |= (spk.flags & speaker_flags_three_dimensional) ? FMOD_3D : FMOD_2D;
        sound_mode |= (spk.flags & speaker_flags_loop) ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;

        //Load the sound
        //Construction of the path -> root + key
        if (system->createSound((root + spk.sound_name.data()).c_str(), sound_mode, nullptr, &sound) != FMOD_OK)
        {
            std::cerr << "Sound not finded\n";
            std::cerr << "Route: " + root + spk.sound_name.data() + "\n";
            std::cout << "Working dir: " << std::filesystem::current_path() << std::endl;
            return;
        }

        //save the sound
        //The key is the name of the sound without the extension

        // FIXME: see if `emplace` does replace the value if it was already present or not. Compare `emplace` with `operator[]`
        m_sounds.emplace(spk.sound_name.data(), sound);
    }

    void audio::unload_sound(const std::string& sound_name)
    {
        auto sound_to_free = m_sounds.find(sound_name);
        if (sound_to_free == m_sounds.end()) {
            tasy::debugbreak_fail_message("Sound " + sound_name + " not found");
        }

        sound_to_free->second->release();
        m_sounds.erase(sound_to_free);
    }

    bool audio::play_sound(const tasy::ecs &ecs, tasy::entity ent_ID) {

        auto& spk = ecs.find<speaker>(ecs::SPEAKER_CMP_ID, ent_ID);

        // NOTE: how on earth you play a sound without fmod? Why would you allow anyone to call this function without `system` initialized?
        // SEE: `<./tasy_audio.cpp:164>`
        if (!system) tasy_unlikely {
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::play_sound");
        }

        int num_channel_ID = next_channel_ID++;
        auto sound = m_sounds.find(spk.sound_name.data());

        if (sound == m_sounds.end()) {  //Sound not finded

            std::cerr << "Sound " + std::string (spk.sound_name.data()) + " not saved\n";
            return false;
        }

        FMOD::Channel* channel = nullptr;
        (void)channel;

        system->playSound(m_sounds[spk.sound_name.data()].get(), nullptr, spk.flags & speaker_flags_mute, &channel);

        channel->setVolume(spk.volume);

        if (spk.flags & speaker_flags_three_dimensional) {

            FMOD_MODE curr_mode;
            sound->second->getMode(&curr_mode);

            //If the sound is 3D
            if (curr_mode & FMOD_3D) {

                const auto ent_pos = ecs.find<const position>(ecs::POSITION_CMP_ID, ent_ID);

                FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);
                channel->set3DAttributes(&pos, nullptr);

                channel->setVolume(db_to_volume(spk.volume));
                channel->setPaused(false);

                m_channels[num_channel_ID].reset(channel);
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

        // SEE: <./tasy_audio.cpp:164>
        if (channel == m_channels.end()) tasy_unlikely {
            tasy::debugbreak_fail_message("Channel does not exist");
        }

        bool playing = false;

        if (channel->second) tasy_likely {
            channel->second->isPlaying(&playing);

            if (playing)
                channel->second->stop();
        } else {
            tasy::debugbreak_fail_message("fatal error: stored channel mismatch. A null channel was registered inside the map.");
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

    void audio::set_channel_3d_position(const tasy::ecs &ecs, int num_channel_ID, int ent_ID)
    {
        auto channel = m_channels.find(num_channel_ID);

        // SEE: <./tasy_audio.cpp:164>
        if (channel == m_channels.end()) {
            tasy::debugbreak_fail_message("Channel does not exist");
        }

        const auto ent_pos = ecs.find<const position>(ecs::POSITION_CMP_ID, ent_ID);

        FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);

        channel->second->set3DAttributes(&pos, NULL);
    }

    void audio::set_channel_volume(const tasy::ecs &ecs, int num_channel_ID, int entID)
    {
        const auto& spk = ecs.find<speaker>(ecs::SPEAKER_CMP_ID, entID);

        auto channel = m_channels.find(num_channel_ID);

        if (channel == m_channels.end())    //The channel dont exist
            return;

        channel->second->setVolume(db_to_volume(spk.volume));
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