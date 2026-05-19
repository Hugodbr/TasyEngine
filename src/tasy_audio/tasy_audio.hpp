#pragma once
#include "tasy_speaker.hpp"
#include "tasy_speaker_core.hpp"
#include "tasy_speaker_spatial.hpp"
#include "tasy_bank.hpp"
#include "tasy_event.hpp"
#include "tasy_event_spatial.hpp"
#include "tasy_listener.hpp"

#include <tasy_ecs.hpp>
#include <hamilton/tasy_vec.hpp>

#include <fmod.hpp>
#include <fmod_studio.hpp>
#include <string>
#include <unordered_map>

namespace tasy {

    class audio
    {

    private:
    
#pragma region Deleters

        inline static constexpr auto fmod_system_deleter = [](FMOD::System* ptr) {
            ptr->close();
            ptr->release();
            };

        inline static constexpr auto fmod_studio_system_deleter = [](FMOD::Studio::System* ptr) {
            // XXX: investigate
            // ptr->unloadAll(); 
            ptr->release();
            };

        inline static constexpr auto fmod_sound_deleter = [](FMOD::Sound* ptr) {
            ptr->release();
            };

        inline static constexpr auto fmod_channel_deleter = [](FMOD::Channel* ptr) {
            ptr->stop();
            };

        inline static constexpr auto fmod_studio_event_deleter = [](FMOD::Studio::EventInstance* ptr) {
            ptr->stop(FMOD_STUDIO_STOP_IMMEDIATE);
            };

        inline static constexpr auto fmod_studio_bank_deleter = [](FMOD::Studio::Bank* ptr) {
            (void)ptr;
            // TODO: review if we need to free the banks!
            // ptr->unload();
            };

        std::unique_ptr<FMOD::System, decltype(fmod_system_deleter)> system{ nullptr, fmod_system_deleter };
        std::unique_ptr<FMOD::Studio::System, decltype(fmod_studio_system_deleter)> S_system{ nullptr, fmod_studio_system_deleter };

#pragma endregion
    
        using sound_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Sound, decltype(fmod_sound_deleter)>>;
        using channel_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Channel, decltype(fmod_channel_deleter)>>;
        using event_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::EventInstance, decltype(fmod_studio_event_deleter)>>;
        using bank_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::Bank, decltype(fmod_studio_bank_deleter)>>;


        sound_map m_sounds{};
        channel_map m_channels{};
        event_map m_events{};
        bank_map m_banks{};

        std::string root{};   //Root for the paths of the sounds

        void load_master_bank();

    public:    // NOTE: no longer accepts ecs, we request it when we need it

        struct event_handle {
            void* instance = nullptr;
        };

        bool init();    // Create and init the system
       
        void close();   // Close and free the system
        void update(const tasy::ecs& ecs);

#pragma region Events

        void load_all_banks();

        void load_bank(const bank& bank);

        // PRE:     The event is not empty and valid in FMOD
        // POST:    The event is loaded and ready to play
        void load_event(event& event);

        void load_event_by_name(const tasy::entity id, const std::string);

        // PRE:     The event is loaded
        // POST:    The event is playing
        void play_event(event_handle event);

        void play_event_by_name(const tasy::entity id, const std::string);

        // PRE:     The event is playing
        // POST:    The event is stopped
        void stop_event(event_handle event);

        bool get_event_parameter(audio::event_handle event, const std::string& event_parameter, float &parameter);

        bool set_event_parameter(audio::event_handle event, const std::string& parameter_name, float f_value);

        void stop_all_events();

#pragma endregion

#pragma region Sounds

    // Load and save a new sound
    // PRE:     The speaker is not empty and valid
    // POST:    The sound is loaded and ready to play
    void load_sound(const speaker& spk);

    // Play a sound that is must be loaded before with load_sound
    // The key is the name of the sound without the extension
    bool play_sound(const tasy::ecs& ecs, tasy::entity entID);

    bool play_sound_by_name(const tasy::ecs& ecs, tasy::entity entID, const std::string name);

    // Free a saved sound
    void unload_sound(const std::string& sound_Name);

    void unload_all_sounds();

#pragma endregion

#pragma region Channels

    bool stop_channel(const tasy::ecs& ecs, tasy::entity entID);

    void stop_all_channels();

    void set_channel_3d_position(const tasy::ecs &ecs, std::string channel_ID, const int &ent_ID);

    void set_channel_volume(const tasy::ecs &ecs, std::string channel_ID, int entID);

#pragma endregion

    void set_3d_listener_and_orientation(const tasy::ecs& ecs, tasy::entity listenerID);

    void set_event_3d_attributes(const tasy::ecs& ecs, tasy::entity entID);

    float db_to_volume(float db);

    float volume_to_db(float volume);

    FMOD_VECTOR vector_to_Fmod(const tasy::vec3<float>& vPosition);
    FMOD_STUDIO_LOAD_BANK_FLAGS bank_flags_to_fmod(BANK_FLAGS flag);
    
};
}