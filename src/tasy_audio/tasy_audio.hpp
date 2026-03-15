#pragma once
#include <fmod.hpp>
#include <fmod_studio.hpp>
#include <string>
#include <unordered_map>

namespace tasy {
    class audio
    {

    private:
        // FIXME: RAII!
        FMOD::System* system;
        FMOD::Studio::System* mpStudioSystem;

        std::unordered_map <std::string, FMOD::Sound*> sound_map;   //map of the sounds that are being used in the game
        std::unordered_map <int, FMOD::Channel*> channel_map;
        std::unordered_map <std::string, FMOD::Studio::EventInstance*> event_map;
        std::string root;   //Root for the paths of the sounds

        int mn_next_channel_ID;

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

        void load_sound(const std::string& sound_name);     // Load and save a new sound
        // La idea es que los siguientes parametros los pille de los componentes de la entidad
        // bool bLooping = false, bool bStream = false

        void un_load_sound(const std::string& sound_name);  // Free a sound saved

        bool play_sound(const std::string& sound_name, bool loop); // Play a sound saved
        // const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f

#pragma endregion

#pragma region Channels

        void stop_channel(int num_channel_ID);
        
        void stop_all_channels();

        void set_channel_3d_position(int num_channel_ID);
        //Lo cogemos de un componente seguramente
        //, const Vector3& vPosition

        void set_channel_volume(int num_Channel_ID, float f_volume_dB);

        bool is_playing(int num_channel_ID) const;

#pragma endregion


        void set_3d_listener_and_orientation();
        //La idea es que los siguientes parametros los pille de los diferentes componentes de la entidad
        //const Vector3& vPos = Vector3{ 0, 0, 0 }, float fVolumedB = 0.0f

        //No estoy segura de que vayamos a utilizar estos métodos la verdad
        float db_to_volume(float db);
        float volume_to_db(float volume);

        //FMOD_VECTOR VectorToFmod(const Vector& vPosition);
        //Esto habrá que adaptarlo tambien

    };
}