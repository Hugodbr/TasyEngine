#pragma once
#include "tasy_speaker.hpp"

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
    
    tasy::ecs* ecs;
    // FIXME: RAII!
    FMOD::System* system;
    FMOD::Studio::System* S_system;

    int next_channel_ID;

    typedef std::unordered_map <std::string, FMOD::Sound*> sound_map;
    typedef std::unordered_map <int, FMOD::Channel*> channel_map;
    typedef std::unordered_map <std::string, FMOD::Studio::EventInstance*> event_map;
    typedef std::unordered_map <std::string, FMOD::Studio::Bank*> bank_map;

    sound_map m_sounds;
    channel_map m_channels;
    event_map m_events;
    bank_map m_banks;

    std::string root;   //Root for the paths of the sounds

        std::unordered_map <std::string, FMOD::Sound*> sound_map;   //map of the sounds that are being used in the game
        std::unordered_map <int, FMOD::Channel*> channel_map;
        std::unordered_map <std::string, FMOD::Studio::EventInstance*> event_map;
        std::string root;   //Root for the paths of the sounds

        int mn_next_channel_ID;

    public:
    enum class BANK_FLAGS : unsigned int {
        BANK_NORMAL = 0x00000000,
        BANK_NONBLOKING = 0x00000001,
        BANK_DECOMPRESS_SAMPLES = 0x00000002,
        BANK_UNENCRYPTED = 0x00000004

    };

    audio();
    ~audio();

    bool init(tasy::ecs& e);    // Create and init the system
       
    void close();   // Close and free the system

        audio();
        ~audio();

#pragma region Events

    void load_bank(const std::string& bank_name, BANK_FLAGS flags);

    void load_event(const std::string& event_name);

    void play_event(const std::string& event_name);

    void stop_event(const std::string& event_name, bool b_immediate = false);

    void get_event_parameter(const std::string& event_name, const std::string& event_parameter, float* parameter);

    void set_event_parameter(const std::string& event_name, const std::string& parameter_name, float* f_value);

    bool is_event_playing(const std::string& event_name) const;

    void stop_all_events();

#pragma endregion

#pragma region Sounds
    
    // Load the sound of all the entities with speaker
    void load_all_sounds();

    // Load and save a new sound
    void load_sound(const tasy::speaker& spk);

    // Free a saved sound
    void unload_sound(const std::string& sound_Name);

    // Play a sound that is must be loaded before with load_sound
    // The key is the name of the sound without the extension
    bool play_sound(tasy::entity entID);

    void unload_all_sounds();

#pragma endregion

#pragma region Channels

    void stop_channel(int num_channel_ID);

    void stop_all_channels();

    void set_channel_3d_position(int num_channel_ID, int ent_ID);

    void set_channel_volume(int num_channel_ID, int entID);

    bool is_playing(int num_channel_ID) const;

#pragma endregion

    void set_3d_listener_and_orientation();

    float db_to_volume(float db);

    float volume_to_db(float volume);

    FMOD_VECTOR vector_to_Fmod(const tasy::vec3<float>& vPosition);
    FMOD_STUDIO_LOAD_BANK_FLAGS bank_flags_to_fmod(BANK_FLAGS flag);
    
};
}