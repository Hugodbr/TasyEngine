#pragma once

#include <hamilton/tasy_vec.hpp>
#include "../tasy_rendering_types.hpp"

namespace tasy{

    struct particle_generator{
        static constexpr int max_string_length = 32;
        //Max number of simultaneous particles
        int quota;
        //Name of the texture to use for the particles
        char texture_name[max_string_length];

        vec2_f32 particle_size;
		//This is supossing the rotation is Quat::identity, otherwise it will the rotate with the entity orientation
		vec3_f32 emision_direction;
        float particles_initial_velocity;
        float angle;
		int particles_per_second;

        float time_to_live;

        //range from 0 to 1
		tasy::vec4_f32 start_color;
        //range from 0 to 1
        tasy::vec4_f32 end_color;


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

        emitter_type type;


        //AFFECTORS
        vec3_f32 force_for_particles_per_tick = {0.0f,0.0f,0.0f};
        vec4_f32 colour_change_per_tick = {0.0f,0.0f,0.0f,0.0f};
        float particle_scale_per_tick=1;

		//DO NOT MODIFY THIS, this is used internally to keep track of wich particle generator this component is associated with
        using tasy_particle_generator_id_t = rendering_scene_object_identifier;
		tasy_particle_generator_id_t particle_generator_id;
    };
}