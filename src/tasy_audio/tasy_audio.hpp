#pragma once
#include <fmod.hpp>
#include <fmod_studio.hpp>
#include <string>
#include <unordered_map>

namespace tasy{
class audio
{

private:
    // FIXME: RAII!
    FMOD::System* system;
    FMOD::Studio::System* S_system;


    typedef std::unordered_map <std::string, FMOD::Sound*> sound_map;
    typedef std::unordered_map <int, FMOD::Channel*> channel_map;
    typedef std::unordered_map <std::string, FMOD::Studio::EventInstance*> event_map;

    sound_map m_sounds;
    channel_map m_channels;
    event_map m_events;

    std::string root;   //Root for the paths of the sounds

public:

    audio();
    ~audio();

    bool init();    // Create and init the system
   
    void close();   // Close and free the system

    void update();

#pragma region Events

    void load_event(const std::string& event_name);

    void play_event(const std::string& event_name);

    void stop_event(const std::string& event_name, bool b_immediate = false);

    void get_event_parameter(const std::string& event_name, const std::string& event_parameter, float* parameter);

    void set_event_parameter(const std::string& event_name, const std::string& parameter_name, float f_value);

    bool is_event_playing(const std::string& event_name) const;

#pragma endregion

#pragma region Sounds
    
    // Load and save a new sound
    void load_sound(const std::string& path);

    // Free a saved sound
    void un_load_sound(const std::string& sound_Name);

    // Play a sound that is must be loaded before with load_sound
    // The key is the name of the sound without the extension
    bool play_sound(const std::string& key, bool loop);

#pragma endregion

#pragma region Channels

    void stop_channel(int num_channel_ID);

    void stop_all_channels();

    void set_channel_3d_position(int num_channel_ID);

    void set_channel_volume(int num_channel_ID, float f_volume_dB);

    bool is_playing(int num_channel_ID) const;

#pragma endregion

    void set_3d_listener_and_orientation();

    float db_to_volume(float db);

    float volume_to_db(float volume);
};
}