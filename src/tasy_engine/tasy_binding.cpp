#include "tasy_binding.hpp"
#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>
#include <hamilton/tasy_spatial.hpp>

#include <tasy_speaker.hpp>
#include <components/tasy_particle_generator.hpp>
#include <components/tasy_light.hpp>

#include <tasy_position.hpp>
#include <tasy_velocity.hpp>
#include <tasy_acceleration.hpp>
#include <tasy_orientation.hpp>
#include <tasy_scale.hpp>
#include <tasy_aabb.hpp>

#include <tasy_button.hpp>
#include <components/tasy_world_image.hpp>
#include <components/tasy_camera.hpp>
#include <components/tasy_rendering_entity.hpp>
#include <components/tasy_node.hpp>
#include <2d_rendering/components/tasy_uitext.hpp>
#include <2d_rendering/components/tasy_image2d.hpp>

#include <tasy_bank.hpp>
#include <tasy_speaker_core.hpp>
#include <tasy_speaker_spatial.hpp>
#include <tasy_event.hpp>
#include <tasy_listener.hpp>

#include <tasy_rect.hpp>

#include <frontend/components/tasy_physics_sensors.hpp>
#include <frontend/components/tasy_physics_colliders.hpp>
#include <frontend/components/tasy_physics_rigidbodies.hpp>
#include <frontend/components/tasy_physics_collision_data.hpp>


namespace tasy {
    static void register_engine_types_vector(tasy::lua_user &binder) {
       binder.register_usertype<tasy::vec2_f32>("Vec2",
           // 1. FACTORY: teach how to build a Vec3 from Lua
           // sol::call_constructor,
           sol::factories(
               make_vec2_f32_zero, make_vec2_f32
           ),
           // 2. PROPERTIES: We use lambdas to call the correct function x()
           "x", sol::property(
               [](const tasy::vec2_f32& v) -> float { return v.x(); }, // Getter
               [](tasy::vec2_f32& v, float val) { v.x() = val; } // Setter
           ),
           "y", sol::property(
               [](const tasy::vec2_f32& v) -> float { return v.y(); },
               [](tasy::vec2_f32& v, float val) { v.y() = val; }
           )
       );
       binder.register_usertype<tasy::vec3_f32>("Vec3",
           // 1. FACTORY: teach how to build a Vec3 from Lua
           // sol::call_constructor,
           sol::factories(
               make_vec3_f32_zero, make_vec3_f32
           ),
           // 2. PROPERTIES: We use lambdas to call the correct function x()
           "x", sol::property(
               [](const tasy::vec3_f32& v) -> float { return v.x(); }, // Getter
               [](tasy::vec3_f32& v, float val) { v.x() = val; } // Setter
           ),
           "y", sol::property(
               [](const tasy::vec3_f32& v) -> float { return v.y(); },
               [](tasy::vec3_f32& v, float val) { v.y() = val; }
           ),
           "z", sol::property(
               [](const tasy::vec3_f32& v) -> float { return v.z(); },
               [](tasy::vec3_f32& v, float val) { v.z() = val; }
           )
       );
       binder.register_usertype<tasy::vec4_f32>("Vec4",
           // 1. FACTORY: teach how to build a Vec4 from Lua
           // sol::call_constructor,
           sol::factories(
               make_vec4_f32_zero, make_vec4_f32
           ),
           // 2. PROPERTIES: We use lambdas to call the correct function x()
           "x", sol::property(
               [](const tasy::vec4_f32& v) -> float { return v.x(); }, // Getter
               [](tasy::vec4_f32& v, float val) { v.x() = val; } // Setter
           ),
           "y", sol::property(
               [](const tasy::vec4_f32& v) -> float { return v.y(); },
               [](tasy::vec4_f32& v, float val) { v.y() = val; }
           ),
           "z", sol::property(
               [](const tasy::vec4_f32& v) -> float { return v.z(); },
               [](tasy::vec4_f32& v, float val) { v.z() = val; }
           ),
           "w", sol::property(
               [](const tasy::vec4_f32& v) -> float { return v.w(); },
               [](tasy::vec4_f32& v, float val) { v.w() = val; }
           )
       );
    }
    static void register_engine_types_quaternion(tasy::lua_user &binder) {
       binder.register_usertype<tasy::quaternion_f32>("Quaternion",
           // 1. FACTORY: teach how to build a Quaternion from Lua
           // sol::call_constructor,
           sol::factories(
               make_quaternion_f32_identity, make_quaternion_f32,
               quaternion_f32_from_axis_angle, quaternion_f32_look_z_up_lh, quaternion_f32_look_z_up_rh
           ),
           // 2. PROPERTIES: We use lambdas to call the correct function x()
           "i", sol::property(
               [](const tasy::quaternion_f32& q) -> float { return q.i; }, // Getter
               [](tasy::quaternion_f32& q, float val) { q.i = val; } // Setter
           ),
           "j", sol::property(
               [](const tasy::quaternion_f32& q) -> float { return q.j; },
               [](tasy::quaternion_f32& q, float val) { q.j = val; }
           ),
           "k", sol::property(
               [](const tasy::quaternion_f32& q) -> float { return q.k; },
               [](tasy::quaternion_f32& q, float val) { q.k = val; }
           ),
           "r", sol::property(
               [](const tasy::quaternion_f32& q) -> float { return q.r; },
               [](tasy::quaternion_f32& q, float val) { q.r = val; }
           )
       );
    }
    static void register_engine_types_enum(tasy::lua_user &binder) {
       binder.register_enum_readonly("LightTypes",
           "point", tasy::light::types::LT_POINT,
           "directional", tasy::light::types::LT_DIRECTIONAL,
           "spotlight", tasy::light::types::LT_SPOTLIGHT,
           "rectlight", tasy::light::types::LT_RECLIGHT
       );
       binder.register_enum_readonly("EmitterType",
           "point", tasy::particle_generator::emitter_type::et_point,
           "box", tasy::particle_generator::emitter_type::et_box,
           "cylinder", tasy::particle_generator::emitter_type::et_cylinder,
           "ellipsoid", tasy::particle_generator::emitter_type::et_ellipsoid,
           "hollow_ellipsoid", tasy::particle_generator::emitter_type::et_hollow_ellipsoid,
           "ring", tasy::particle_generator::emitter_type::et_ring
       );
       binder.register_enum_readonly("ParticleType",
           "soft_circle", tasy::particle_generator::particle_type::PT_SOFT_CIRCLE,
           "hard_circle", tasy::particle_generator::particle_type::PT_HARD_CIRCLE,
           "star", tasy::particle_generator::particle_type::PT_STAR,
           "square", tasy::particle_generator::particle_type::PT_SQUARE,
           "smoke", tasy::particle_generator::particle_type::PT_SMOKE
       );
       binder.register_enum_readonly("SpeakerFlags",
           "point", tasy::speaker::speaker_flags::speaker_flags_none,
           "mute", tasy::speaker::speaker_flags::speaker_flags_mute,
           "loop", tasy::speaker::speaker_flags::speaker_flags_loop,
           "dimensional", tasy::speaker::speaker_flags::speaker_flags_three_dimensional
       );
    }
    
    void register_engine_types(tasy::lua_user &binder) {
       register_engine_types_vector(binder);
       register_engine_types_quaternion(binder);
       register_engine_types_enum(binder);
    }

    void register_engine_components(tasy::ecs &ecs, tasy::lua_user &binder) {
        (void)binder;
        tasy::register_component<position>(ecs);
        tasy::register_component<orientation>(ecs);
        tasy::register_component<scale>(ecs);

        tasy::register_component<rendering_entity>(ecs);
        tasy::register_component<aabb>(ecs);

        tasy::register_component<world_image>(ecs);
        tasy::register_component<camera>(ecs);
        tasy::register_component<light>(ecs);
        tasy::register_component<particle_generator>(ecs);
        tasy::register_component<node>(ecs);

        tasy::register_component<button>(ecs);
        tasy::register_component<image2d>(ecs);
        tasy::register_component<uitext>(ecs);
        tasy::register_component<rect>(ecs);

        tasy::register_component<speaker>(ecs);
        tasy::register_component<speaker_core>(ecs);
        tasy::register_component<speaker_spatial>(ecs);
        tasy::register_component<bank>(ecs);
        tasy::register_component<event>(ecs);
        tasy::register_component<listener>(ecs);

        tasy::register_component<velocity>(ecs);
        tasy::register_component<acceleration>(ecs);

        tasy::register_component<rigidbody_static>(ecs);
        tasy::register_component<rigidbody_dynamic>(ecs);
        tasy::register_component<rigidbody_kinematic>(ecs);

        tasy::register_component<physics_material>(ecs);

        tasy::register_component<collider_autofit>(ecs);
        tasy::register_component<collider_box>(ecs);
        tasy::register_component<collider_sphere>(ecs);
        tasy::register_component<collider_capsule>(ecs);

        tasy::register_component<sensor_fit_with_offset>(ecs);
        tasy::register_component<sensor_box>(ecs);
        tasy::register_component<sensor_sphere>(ecs);
        tasy::register_component<sensor_capsule>(ecs);
        tasy::register_component<collision>(ecs);
    }
}