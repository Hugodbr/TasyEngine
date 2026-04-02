#pragma once
#include "tasy_speaker.hpp"
#include "tasy_bank.hpp"

//#include <tasy_position.hpp>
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

        using channel_ID = int16_t;

        channel_ID next_channel_ID{ (std::numeric_limits<channel_ID>::max)() };
    
        using sound_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Sound, decltype(fmod_sound_deleter)>>;
        using channel_map = std::unordered_map <int, std::unique_ptr<FMOD::Channel, decltype(fmod_channel_deleter)>>;
        using event_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::EventInstance, decltype(fmod_studio_event_deleter)>>;
        using bank_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::Bank, decltype(fmod_studio_bank_deleter)>>;


        sound_map m_sounds{};
        channel_map m_channels{};
        event_map m_events{};
        bank_map m_banks{};

        std::string root{};   //Root for the paths of the sounds

    public:    // NOTE: no longer accepts ecs, we request it when we need it

        struct event_handle {
            FMOD::Studio::EventInstance* instance{};
        };

        void init();    // Create and init the system
       
        void close();   // Close and free the system
        void update();

#pragma region Events

    void load_all_banks(const tasy::ecs &ecs);

    void load_bank(const std::string& bank_name, tasy::BANK_FLAGS flags);

    // PRE:     The event is not empty and valid in FMOD
    // POST:    The event is loaded and ready to play
    event_handle load_event(const std::string& event);

    // PRE:     The event is loaded
    // POST:    The event is playing
    void play_event(event_handle event);

    // PRE:     The event is playing
    // POST:    The event is stopped
    void stop_event(event_handle event);

    bool get_event_parameter(audio::event_handle event, const std::string& event_parameter, float &parameter);

    bool set_event_parameter(audio::event_handle event, const std::string& parameter_name, float f_value);

    void stop_all_events();

#pragma endregion

#pragma region Sounds
    
    // Load the sound of all the entities with speaker
    void load_all_sounds(const tasy::ecs &ecs);

    // Load and save a new sound
    // PRE:     The speaker is not empty and valid
    // POST:    The sound is loaded and ready to play
    void load_sound(const tasy::speaker& spk);

    // Play a sound that is must be loaded before with load_sound
    // The key is the name of the sound without the extension
    bool play_sound(const tasy::ecs& ecs, tasy::entity entID);

    // Free a saved sound
    void unload_sound(const std::string& sound_Name);

    void unload_all_sounds();

#pragma endregion

#pragma region Channels

    void stop_channel(int num_channel_ID);

    void stop_all_channels();

    void set_channel_3d_position(const tasy::ecs &ecs, int num_channel_ID, const int &ent_ID);

    void set_channel_volume(const tasy::ecs &ecs, int num_channel_ID, int entID);

#pragma endregion

    void set_3d_listener_and_orientation();

    float db_to_volume(float db);

    float volume_to_db(float volume);

    FMOD_VECTOR vector_to_Fmod(const tasy::vec3<float>& vPosition);
    FMOD_STUDIO_LOAD_BANK_FLAGS bank_flags_to_fmod(BANK_FLAGS flag);
    
};
}