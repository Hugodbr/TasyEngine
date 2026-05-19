#include "tasy_audio.hpp"
#include <tasy_error.hpp>
#include <tasy_position.hpp>
#include <tasy_orientation.hpp>
#include <iostream>
#include <vector>
#include <filesystem>
#include <cmath>

namespace tasy {

    bool audio::init() {
        FMOD::System *fmod{nullptr};
        if (FMOD::System_Create(&fmod) != FMOD_OK) {
            std::cerr << "[tasy_audio] FMOD::System_Create failed\n";
            return false;
        }
        system.reset(fmod);

        if (fmod->init(512, FMOD_INIT_NORMAL, nullptr) != FMOD_OK) {
            std::cerr << "[tasy_audio] fmod->init failed\n";
            return false;
        }

        FMOD::Studio::System *studio{nullptr};
        if (FMOD::Studio::System::create(&studio) != FMOD_OK) {
            std::cerr << "[tasy_audio] S_system->initialize failed\n";
            return false;
        }
        S_system.reset(studio);

        S_system->getCoreSystem(&fmod);
        system.reset(fmod);
        if (S_system->initialize(32, FMOD_STUDIO_INIT_LIVEUPDATE, FMOD_INIT_PROFILE_ENABLE, NULL) != FMOD_OK) {
            std::cerr << "[tasy_audio] S_system->initialize failed\n";
            return false;
        }

        root = "assets/Sound/";
        return true;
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

    void audio::update(const tasy::ecs& ecs)
    {
        for (auto [listener, comp1] : ecs.iter_leading<tasy::listener>()) {
            set_3d_listener_and_orientation(ecs, listener);
        }

        for (auto [ent, spatial] : ecs.iter_leading<tasy::event_spatial>()) {
            set_event_3d_attributes(ecs, ent);
        }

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

    void audio::load_master_bank()
    {
        if (!m_banks.contains("master_strings")) {
            FMOD::Studio::Bank* fmod_bank;

            if (S_system->loadBankFile((root + "Master.strings.bank").c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &fmod_bank) != FMOD_OK) tasy_unlikely
            {
                tasy::debugbreak_fail_message(
                    "Bank not found\n"
                    "Route: " + root + "Master.strings.bank\n"
                    "Working dir: " +
                    std::filesystem::current_path().string());
            }
            
            if (fmod_bank != nullptr) tasy_likely{
                m_banks["master_strings"].reset(fmod_bank);
            }

            else {
                tasy::debugbreak_fail_message("fatal error: FMOD::Studio::System::loadBankFile succeded but returned a nullptr bank");
            }
                
        }
    }

    void audio::load_all_banks()
    {
        for (const auto& entry : std::filesystem::directory_iterator(root)) {
            //If the field ends in '.bank'
            if (entry.path().extension() == ".bank") {

                const std::string path = entry.path().string();

                //Not reload
                if (m_banks.contains(path))
                    continue;

                FMOD::Studio::Bank* bank = nullptr;

                if (S_system->loadBankFile(path.c_str(), FMOD_STUDIO_LOAD_BANK_NORMAL, &bank) == FMOD_OK) {
                    m_banks[path].reset(bank);
                }
                else {
                    tasy::debugbreak_fail_message(
                        "Bank not found\n"
                        "Route: " + root + path + '\n'+
                        "Working dir: " +
                        std::filesystem::current_path().string());
                }
            }
        }
        //load_master_bank();
    }

    void audio::load_bank(const bank& bank)
    {
        if (!system) tasy_unlikely
        {
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::load_sound");
        }

        //If is already loaded, return
            if (m_banks.contains(bank.bank_name.data()))
                return;

        FMOD::Studio::Bank* fmod_bank;
        const std::string filepath{std::string{root}.append(bank.bank_name.data())};
        if (S_system->loadBankFile(filepath.c_str(), bank_flags_to_fmod(bank.bank_flag), &fmod_bank) != FMOD_OK) {
            tasy::debugbreak_fail_message(
                "Bank not found\n"
                "Route: " + filepath );
        }

        if (fmod_bank != nullptr) tasy_likely {
            m_banks[bank.bank_name.data()].reset(fmod_bank);
        } else {
            tasy::debugbreak_fail_message("fatal error: FMOD::Studio::System::loadBankFile succeded but returned a nullptr bank");
        }

        //if the master is not loaded, load the master
        load_master_bank();

    }

    void audio::load_event(tasy::event& vnt)
    {
        if (!system) tasy_unlikely{
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::load_sound");
        }

        if (m_events.contains(vnt.event_name.data()) && vnt.instance != nullptr) {

            return;
        }

        FMOD::Studio::EventDescription* event_description = nullptr;

        std::string path = "event:/";
        FMOD_RESULT res = S_system->getEvent((path + vnt.event_name.data()).c_str(), &event_description);

        if (res != FMOD_OK) {

            //Maybe the bank is not loaded
            load_all_banks();

            //Try again 
            res = S_system->getEvent((path + vnt.event_name.data()).c_str(), &event_description);

            if (res != FMOD_OK) {
                std::string mes = "Event not found even after loading banks: ";
                tasy::debugbreak_fail_message(mes + vnt.event_name.data());
            }
        }
        
        FMOD::Studio::EventInstance* event_instance = nullptr;
        event_description->createInstance(&event_instance);

        m_events[vnt.event_name.data()].reset(event_instance);

        vnt.instance = event_instance;
    }

    void audio::load_event_by_name(const tasy::entity id, const std::string event)
    {
        if (!system) tasy_unlikely{
           tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::load_sound");
        }

        if (m_events.contains(event)) {

            return;
        }

        FMOD::Studio::EventDescription* event_description = nullptr;

        std::string path = "event:/";
        FMOD_RESULT res = S_system->getEvent((path + event).c_str(), &event_description);

        if (res != FMOD_OK) {

            //Maybe the bank is not loaded
            load_all_banks();

            //Try again 
            res = S_system->getEvent((path + event).c_str(), &event_description);

            if (res != FMOD_OK) {
                std::string mes = "Event not found even after loading banks: ";
                tasy::debugbreak_fail_message(mes + event);
            }
        }

        FMOD::Studio::EventInstance* event_instance = nullptr;
        event_description->createInstance(&event_instance);

        m_events[(event + std::to_string(id)).c_str()].reset(event_instance);
    }

    void audio::play_event(audio::event_handle event)
    {
        assert(event.instance);
        auto* inst = static_cast<FMOD::Studio::EventInstance*>(event.instance);
        inst->start();
    }

    void audio::play_event_by_name(const tasy::entity id, const std::string event) {
        assert(m_events.contains((event + std::to_string(id)).c_str()));
        m_events[(event + std::to_string(id)).c_str()]->start();
    }

    void audio::stop_event(audio::event_handle event)
    {
        assert(event.instance);
        auto* inst = static_cast<FMOD::Studio::EventInstance*>(event.instance);
        inst->stop(FMOD_STUDIO_STOP_ALLOWFADEOUT);
    }

    bool audio::get_event_parameter(audio::event_handle event, const std::string& event_parameter, float &parameter)
    {
        assert(event.instance);
        auto* inst = static_cast<FMOD::Studio::EventInstance*>(event.instance);
        inst->getParameterByName(event_parameter.c_str(), &parameter);
        return true;
    }

    bool audio::set_event_parameter(audio::event_handle event, const std::string& parameter_name, float f_value)
    {
        assert(event.instance);
        auto* inst = static_cast<FMOD::Studio::EventInstance*>(event.instance);
        if (inst->setParameterByName(parameter_name.c_str(), f_value) != FMOD_OK) {
            tasy::debugbreak_fail_message("Parametro " + parameter_name + " no encontrado");
        }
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

    void audio::load_sound(const speaker& spk) {

        if (!system) tasy_unlikely {
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::load_sound");
        }

        //If is already loaded, return

        if (m_sounds.contains(spk.sound_name.data()))
            return;

        FMOD::Sound* sound;

        FMOD_MODE sound_mode = FMOD_DEFAULT;
        sound_mode |= (spk.flags & speaker::speaker_flags_three_dimensional) ? FMOD_3D : FMOD_2D;
        sound_mode |= (spk.flags & speaker::speaker_flags_loop) ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;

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

    bool audio::play_sound(const tasy::ecs &ecs, tasy::entity entID) {

        auto& name = ecs.find<speaker>(entID);

        if (!system) tasy_unlikely{
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::play_sound");
        }
        auto sound = m_sounds.find(name.sound_name.data());

        if (sound == m_sounds.end()) {  //Sound not finded

            std::cerr << "Sound " + std::string(name.sound_name.data()) + " not saved\n";
            return false;
        }

        FMOD::Channel* channel = nullptr;
        (void)channel;

        auto& core = ecs.find<speaker_core>(entID);

        system->playSound(m_sounds[name.sound_name.data()].get(), nullptr, name.flags & speaker::speaker_flags_mute, &channel);

        channel->setVolume(core.volume);

        if (name.flags & speaker::speaker_flags_three_dimensional) {

            FMOD_MODE curr_mode;
            sound->second->getMode(&curr_mode);

            //If the sound is 3D
            if (curr_mode & FMOD_3D) {

                const auto ent_pos = ecs.find<const position>(entID);

                FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);
                channel->set3DAttributes(&pos, nullptr);

                channel->setVolume(db_to_volume(core.volume));
                channel->setPaused(false);
            }
        }

        m_channels[name.sound_name.data()].reset(channel);

        return true;
    }

    bool audio::play_sound_by_name(const tasy::ecs& ecs, tasy::entity entID, const std::string name)
    {
        if (!system) tasy_unlikely{
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::play_sound_by_name");
        }

        for (auto [entidad, spk, core] : ecs.iter_leading<speaker, speaker_core>()) {
            if (spk.sound_name.view() == name) {

                auto sound = m_sounds.find(spk.sound_name.data());

                if (sound == m_sounds.end()) {  //Sound not finded

                    std::cerr << "Sound " + std::string(spk.sound_name.data()) + " not saved\n";
                    return false;
                }

                FMOD::Channel* channel = nullptr;

                system->playSound(m_sounds[spk.sound_name.data()].get(), nullptr, spk.flags & speaker::speaker_flags_mute, &channel);

                channel->setVolume(core.volume);

                if (spk.flags & speaker::speaker_flags_three_dimensional) {

                    FMOD_MODE curr_mode;
                    sound->second->getMode(&curr_mode);

                    //If the sound is 3D
                    if (curr_mode & FMOD_3D) {

                        const auto ent_pos = ecs.find<const position>(entID);

                        FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);
                        channel->set3DAttributes(&pos, nullptr);

                        channel->setVolume(db_to_volume(core.volume));
                        channel->setPaused(false);
                    }
                }

                m_channels[spk.sound_name.data()].reset(channel);

                return true;
            }
        }
        return false;
    }

    void audio::unload_all_sounds()
    {
        for (auto it = m_sounds.begin(), it_end = m_sounds.end(); it != it_end; it++) {
            it->second->release();
        }

        m_sounds.clear();
    }

#pragma endregion

#pragma region Channels

    bool audio::stop_channel(const tasy::ecs& ecs, tasy::entity entID)
    {
        auto& name = ecs.find<speaker>(entID);

        if (!system) tasy_unlikely{
            tasy::debugbreak_fail_message("fatal error: FMOD::System is null in call to tasy::audio::play_sound");
        }

        auto channel = m_channels.find(name.sound_name.data());

        // SEE: <./tasy_audio.cpp:164>
        if (channel == m_channels.end()) tasy_unlikely{
            std::cerr << "Channel " + std::string(name.sound_name.data()) + " does not exist\n";
            return false;
        }

        bool playing = false;

        if (channel->second) tasy_likely{
            channel->second->isPlaying(&playing);

            if (playing)
                channel->second->stop();
        }
        else {
            tasy::debugbreak_fail_message("fatal error: stored channel mismatch. A null channel was registered inside the map.");
        }

        m_channels.erase(channel);
        return true;
        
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

    void audio::set_channel_3d_position(const tasy::ecs& ecs, std::string channel_ID, const int &ent_ID)
    {
        auto channel = m_channels.find(channel_ID);

        // SEE: <./tasy_audio.cpp:164>
        if (channel == m_channels.end()) {
            tasy::debugbreak_fail_message("Channel does not exist");
        }

        const auto ent_pos = ecs.find<const position>(ent_ID);

        FMOD_VECTOR pos = vector_to_Fmod(ent_pos.pos);

        channel->second->set3DAttributes(&pos, NULL);
    }

    void audio::set_channel_volume(const tasy::ecs &ecs, std::string channel_ID, int entID)
    {
        const auto& spk = ecs.find<speaker_core>(entID);

        auto channel = m_channels.find(channel_ID);

        if (channel == m_channels.end())    //The channel dont exist
            return;

        channel->second->setVolume(db_to_volume(spk.volume));
    }
    
#pragma endregion

    void audio::set_event_3d_attributes(const tasy::ecs& ecs, tasy::entity entID)
    {
        const auto& evt = ecs.find<tasy::event>(entID);
        if (!evt.instance) return;

        auto pos_opt = ecs.find_ok<tasy::position>(entID);
        if (!pos_opt.has_value()) return;

        auto* inst = static_cast<FMOD::Studio::EventInstance*>(evt.instance);

        FMOD_3D_ATTRIBUTES attributes{};
        attributes.position = vector_to_Fmod(pos_opt.value().get().pos);
        attributes.velocity = {0.0f, 0.0f, 0.0f};
        attributes.forward = {0.0f, 0.0f, -1.0f};
        attributes.up = {0.0f, 1.0f, 0.0f};

        auto ori_opt = ecs.find_ok<tasy::orientation>(entID);
        if (ori_opt.has_value()) {
            const auto& ori = ori_opt.value().get();
            auto rotate_vec = [](const tasy::quaternion_f32& q, float vx, float vy, float vz) -> std::tuple<float, float, float> {
                tasy::quaternion_f32 v{ vx, vy, vz, 0.0f };
                tasy::quaternion_f32 result = q * v * q.conjugate();
                return { result.i, result.j, result.k };
            };
            auto [fx, fy, fz] = rotate_vec(ori.ori, 0.0f, 0.0f, -1.0f);
            auto [ux, uy, uz] = rotate_vec(ori.ori, 0.0f, 1.0f, 0.0f);
            attributes.forward = {fx, fy, fz};
            attributes.up = {ux, uy, uz};
        }

        inst->set3DAttributes(&attributes);

        const auto& spatial = ecs.find<tasy::event_spatial>(entID);
        if (!std::isnan(spatial.min_dist)) {
            inst->setProperty(FMOD_STUDIO_EVENT_PROPERTY_MINIMUM_DISTANCE, spatial.min_dist);
        }
        if (!std::isnan(spatial.max_dist)) {
            inst->setProperty(FMOD_STUDIO_EVENT_PROPERTY_MAXIMUM_DISTANCE, spatial.max_dist);
        }
    }

    void audio::set_3d_listener_and_orientation(const tasy::ecs& ecs, tasy::entity listenerID)
    {
        if (!system) tasy_unlikely{
        tasy::debugbreak_fail_message("fatal error: FMOD::System is null in set_3d_listener_and_orientation");
        }

        const auto& pos = ecs.find<const position>(listenerID);
        const auto& ori = ecs.find<const tasy::orientation>(listenerID);

        // Posicion del listener
        FMOD_VECTOR fmod_pos = vector_to_Fmod(pos.pos);

        // Velocidad (0 si no tienes velocity en el listener)
        FMOD_VECTOR fmod_vel = { 0.0f, 0.0f, 0.0f };

        // Rotamos forward (0,0,-1) y up (0,1,0) con el quaternion
        // Formula: v' = q * v * q^-1
        // Como v es un vector puro (r=0): q * {i=vx, j=vy, k=vz, r=0} * q.conjugate()
        auto rotate_vec = [](const tasy::quaternion_f32& q, float vx, float vy, float vz) -> std::tuple<float, float, float> {
            tasy::quaternion_f32 v{ vx, vy, vz, 0.0f };
            tasy::quaternion_f32 result = q * v * q.conjugate();
            return { result.i, result.j, result.k };
            };

        auto [fx, fy, fz] = rotate_vec(ori.ori, 0.0f, 0.0f, -1.0f);  // forward
        auto [ux, uy, uz] = rotate_vec(ori.ori, 0.0f, 1.0f, 0.0f);  // up

        FMOD_VECTOR fmod_forward = { fx, fy, fz };
        FMOD_VECTOR fmod_up = { ux, uy, uz };

        system->set3DListenerAttributes(0, &fmod_pos, &fmod_vel, &fmod_forward, &fmod_up);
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