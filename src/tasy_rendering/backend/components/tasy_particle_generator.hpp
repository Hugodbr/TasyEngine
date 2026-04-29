#pragma once

#include <hamilton/tasy_vec.hpp>
#include "../tasy_rendering_types.hpp"
#include <tasy_inplace_string.hpp>

namespace tasy{
    using particle_generator_id_t = rendering_scene_object_identifier;
    struct particle_generator{
        static constexpr int max_string_length = 31;
        enum emitter_type {
            et_point,
            et_box,
            et_cylinder,
            et_ellipsoid,
            et_hollow_ellipsoid,
            et_ring,
            //Add more emitter types here
            et_emitter_type_count
        };
        inline static const std::string emitter_type_name[et_emitter_type_count] = {
            "Point",
            "Box",
            "Cylinder",
            "Ellipsoid",
            "HollowEllipsoid",
            "Ring"
        };

        enum particle_type {
            PT_SOFT_CIRCLE,//Bordes semitranslucidos
            PT_HARD_CIRCLE,//Bordes bien definidos
            PT_STAR,
            PT_SQUARE,
            PT_SMOKE,
            PT_COUNT
        };
        inline static const std::string particle_type_name[PT_COUNT] = {
            "tasy/soft_circle",
			"tasy/hard_edges_circle",
            "tasy/star",
			"tasy/square",
			"tasy/smoke"
        };

		//Set this one on creation line this: tasy::particle_generator p_gen_data = {tasy::particle_generator::et_point, tasy::particle_generator::PT_SMOKE};
        emitter_type type;
		particle_type particle_type;

        bool active;
        
        //Only touch the following if you want a
		//BURST PARTICLE GENERATOR (emit a certain number of particles at once and then stop) 
        /*
        float emission_interval_min_duration = 0;
		float emission_interval_max_duration = 0;
		float idle_interval_min_duration = 0;
        float idle_interval_max_duration = 0;
        */


        //Max number of simultaneous particles
        int quota;
        //Name of the texture to use for the particles
        vec2_f32 particle_size;
		//This is supossing the rotation is Quat::identity, otherwise it will the rotate with the entity orientation
		vec3_f32 emision_direction;
        float particles_initial_velocity;
		//in degrees, the angle of deviation in which particles will be emitted, This means particles can deviate [-angle, +angle] degrees from the emision_direction
        float angle;
		float particles_per_second;

        float time_to_live;

        //range from 0 to 1
		tasy::vec4_f32 start_spectrum_initial_color;
        //range from 0 to 1
        tasy::vec4_f32 end_spectrum_initial_color;

        //AFFECTORS
        vec3_f32 force_for_particles_per_second;
        vec4_f32 colour_change_per_second;
        //SIZE
		float particle_min_initial_size;
		float particle_max_initial_size;
		float particle_scale_per_second;
        //ROTATION
        float particle_min_rotation_speed;
        float particle_max_rotation_speed;
		bool particle_generates_with_random_rotation;

		//DO NOT MODIFY THIS, this is used internally to keep track of wich particle generator this component is associated with
		particle_generator_id_t particle_generator_id;

    //DONT TOUCH THIS DIRECTLY, this is used internally
        bool last_frame_active;
    };

    inline constexpr particle_generator make_particle_generator_default() {
        return particle_generator{
		//Set this one on creation line this: tasy::particle_generator p_gen_data = {tasy::particle_generator::et_point, tasy::particle_generator::PT_SMOKE};
        .type = particle_generator::et_point,
		.particle_type = particle_generator::PT_SOFT_CIRCLE,

        .active = true,
        
        //Only touch the following if you want a
		//BURST PARTICLE GENERATOR (emit a certain number of particles at once and then stop) 
        /*
        float emission_interval_min_duration = 0;
		float emission_interval_max_duration = 0;
		float idle_interval_min_duration = 0;
        float idle_interval_max_duration = 0;
        */


        //Max number of simultaneous particles
        .quota = 0,
        //Name of the texture to use for the particles
        .particle_size{0.0f, 0.0f},
		//This is supossing the rotation is Quat::identity, otherwise it will the rotate with the entity orientation
		.emision_direction{0.0f, 0.0f, 0.0f},
        .particles_initial_velocity = 0.0f,
		//in degrees, the angle of deviation in which particles will be emitted, This means particles can deviate [-angle, +angle] degrees from the emision_direction
        .angle = 0.0f,
		.particles_per_second = 0.0f,

        .time_to_live = 0.0f,

        //range from 0 to 1
		.start_spectrum_initial_color{0.0f, 0.0f, 0.0f, 0.0f},
        //range from 0 to 1
        .end_spectrum_initial_color{0.0f, 0.0f, 0.0f, 0.0f},

        //AFFECTORS
        .force_for_particles_per_second{0.0f,0.0f,0.0f},
        .colour_change_per_second{0.0f,0.0f,0.0f,0.0f},
        //SIZE
		.particle_min_initial_size = 1.0f,
		.particle_max_initial_size = 1.0f,
		.particle_scale_per_second = 1.0f,
        //ROTATION
        .particle_min_rotation_speed = 0,
        .particle_max_rotation_speed = 0,
		.particle_generates_with_random_rotation = false,

		//DO NOT MODIFY THIS, this is used internally to keep track of wich particle generator this component is associated with
		.particle_generator_id{(std::numeric_limits<particle_generator_id_t>::max)()},

    //DONT TOUCH THIS DIRECTLY, this is used internally
        .last_frame_active = true,
        };
    }

    struct particle_generator_descriptor {
        particle_generator::emitter_type type_emitter;
		decltype(particle_generator::particle_type) type_particle;

        bool active;
        //Max number of simultaneous particles
        int quota;
        //Name of the texture to use for the particles
        vec2_f32 particle_size;
		//This is supossing the rotation is Quat::identity, otherwise it will the rotate with the entity orientation
		vec3_f32 emision_direction;
        float particles_initial_velocity;
		//in degrees, the angle of deviation in which particles will be emitted, This means particles can deviate [-angle, +angle] degrees from the emision_direction
        float angle;
		float particles_per_second;

        float time_to_live;

        //range from 0 to 1
		tasy::vec4_f32 start_spectrum_initial_color;
        //range from 0 to 1
        tasy::vec4_f32 end_spectrum_initial_color;

        //AFFECTORS
        vec3_f32 force_for_particles_per_second;
        vec4_f32 colour_change_per_second;
        //SIZE
		float particle_min_initial_size;
		float particle_max_initial_size;
		float particle_scale_per_second;
        //ROTATION
        float particle_min_rotation_speed;
        float particle_max_rotation_speed;
		bool particle_generates_with_random_rotation;
    };
    inline constexpr particle_generator_descriptor make_particle_generator_descriptor_default() {
        return particle_generator_descriptor{
            .type_emitter = particle_generator::et_point,
            .type_particle = particle_generator::PT_SOFT_CIRCLE,

            .active = true,
            
            //Only touch the following if you want a
            //BURST PARTICLE GENERATOR (emit a certain number of particles at once and then stop) 
            /*
            float emission_interval_min_duration = 0;
            float emission_interval_max_duration = 0;
            float idle_interval_min_duration = 0;
            float idle_interval_max_duration = 0;
            */


            //Max number of simultaneous particles
            .quota = 0,
            //Name of the texture to use for the particles
            .particle_size{0.0f, 0.0f},
            //This is supossing the rotation is Quat::identity, otherwise it will the rotate with the entity orientation
            .emision_direction{0.0f, 0.0f, 0.0f},
            .particles_initial_velocity = 0.0f,
            //in degrees, the angle of deviation in which particles will be emitted, This means particles can deviate [-angle, +angle] degrees from the emision_direction
            .angle = 0.0f,
            .particles_per_second = 0.0f,

            .time_to_live = 0.0f,

            //range from 0 to 1
            .start_spectrum_initial_color{0.0f, 0.0f, 0.0f, 0.0f},
            //range from 0 to 1
            .end_spectrum_initial_color{0.0f, 0.0f, 0.0f, 0.0f},

            //AFFECTORS
            .force_for_particles_per_second{0.0f,0.0f,0.0f},
            .colour_change_per_second{0.0f,0.0f,0.0f,0.0f},
            //SIZE
            .particle_min_initial_size = 1.0f,
            .particle_max_initial_size = 1.0f,
            .particle_scale_per_second = 1.0f,
            //ROTATION
            .particle_min_rotation_speed = 0,
            .particle_max_rotation_speed = 0,
            .particle_generates_with_random_rotation = false,
        };
    }        
}