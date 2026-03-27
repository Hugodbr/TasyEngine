#pragma once
#include "tasy_speaker.hpp"
#include "tasy_bank.hpp"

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
    
    inline static constexpr auto fmod_system_deleter = [](FMOD::System *ptr) {
        ptr->close();
        ptr->release();
    };
    inline static constexpr auto fmod_studio_system_deleter = [](FMOD::Studio::System *ptr) {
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

    std::unique_ptr<FMOD::System, decltype(fmod_system_deleter)> system{nullptr, fmod_system_deleter};
    std::unique_ptr<FMOD::Studio::System, decltype(fmod_studio_system_deleter)> S_system{nullptr, fmod_studio_system_deleter};

    // FIXME: use a integral type with specific bitwidth and sign: uint32_t, int16_t, size_t, etc.
    // NOTE: prefer to 'poison' the value if default constructed and not 'properly initalized' yet
    // int next_channel_ID{(std::numeric_limits<int>::max)()};
    // NOTE: create an alias for this type as well to add semantics to the type as well. I see that you use it below as well in `channel_map`
    int next_channel_ID{0};

    // NOTE: prefer `using` type-alias over `typedef`
    using sound_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Sound, decltype(fmod_sound_deleter)>>;
    using channel_map = std::unordered_map <int, std::unique_ptr<FMOD::Channel, decltype(fmod_channel_deleter)>>;
    using event_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::EventInstance, decltype(fmod_studio_event_deleter)>>;
    using bank_map = std::unordered_map <std::string, std::unique_ptr<FMOD::Studio::Bank, decltype(fmod_studio_bank_deleter)>>;


    // NOTE: remember to always default-member-initialise fields of a type
    // with `int my_number = 69; // default value`
    // or   `int my_field{42}; // default value`
    // can be empty like here below, thus it will call the type's default constructor
    sound_map m_sounds{};
    channel_map m_channels{};
    event_map m_events{};
    bank_map m_banks{};

    std::string root{};   //Root for the paths of the sounds

    public:    // NOTE: no longer accepts ecs, we request it when we need it
    void init();    // Create and init the system
       
    void close();   // Close and free the system
    void update();

#pragma region Events

    void load_all_banks(const tasy::ecs &ecs);

    void load_bank(const std::string& bank_name, tasy::BANK_FLAGS flags);

    // NOTE: consider strengthening the contracts of these functions:
    // SEE: [`tasy_audio.cpp`](./tasy_audio.cpp:164)
    void load_event(const std::string& event_name);

    bool play_event(const std::string& event_name);

    void stop_event(const std::string& event_name);

    // NOTE: assign with passing a reference not a pointer (that could potentially be null)
    bool get_event_parameter(const std::string& event_name, const std::string& event_parameter, float &parameter);

    bool set_event_parameter(const std::string& event_name, const std::string& parameter_name, float f_value);

    void stop_all_events();

#pragma endregion

#pragma region Sounds
    
    // Load the sound of all the entities with speaker
    void load_all_sounds(const tasy::ecs &ecs);

    // Load and save a new sound
    void load_sound(const tasy::speaker& spk);

    // Free a saved sound
    void unload_sound(const std::string& sound_Name);

    // Play a sound that is must be loaded before with load_sound
    // The key is the name of the sound without the extension
    bool play_sound(const tasy::ecs &ecs, tasy::entity entID);

    void unload_all_sounds();

#pragma endregion

#pragma region Channels

    void stop_channel(int num_channel_ID);

    void stop_all_channels();

    void set_channel_3d_position(const tasy::ecs &ecs, int num_channel_ID, int ent_ID);

    void set_channel_volume(const tasy::ecs &ecs, int num_channel_ID, int entID);

#pragma endregion

    void set_3d_listener_and_orientation();

    float db_to_volume(float db);

    float volume_to_db(float volume);

    FMOD_VECTOR vector_to_Fmod(const tasy::vec3<float>& vPosition);
    FMOD_STUDIO_LOAD_BANK_FLAGS bank_flags_to_fmod(BANK_FLAGS flag);
    
};
}