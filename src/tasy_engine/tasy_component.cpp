#include "tasy_lua_user.hpp"
#include "tasy_engine.hpp"

#include <hamilton/tasy_vec.hpp>
#include <hamilton/tasy_quaternion.hpp>
#include <hamilton/tasy_spatial.hpp>

namespace tasy {
    //static void register_engine_types_vector(tasy::lua_user &binder) {
    //    binder.register_usertype<tasy::vec2_f32>("Vec2",
    //        // 1. FACTORY: teach how to build a Vec3 from Lua
    //        // sol::call_constructor,
    //        sol::factories(
    //            make_vec2_f32_zero, make_vec2_f32
    //        ),
    //        // 2. PROPERTIES: We use lambdas to call the correct function x()
    //        "x", sol::property(
    //            [](const tasy::vec2_f32& v) -> float { return v.x(); }, // Getter
    //            [](tasy::vec2_f32& v, float val) { v.x() = val; } // Setter
    //        ),
    //        "y", sol::property(
    //            [](const tasy::vec2_f32& v) -> float { return v.y(); },
    //            [](tasy::vec2_f32& v, float val) { v.y() = val; }
    //        )
    //    );
    //    binder.register_usertype<tasy::vec3_f32>("Vec3",
    //        // 1. FACTORY: teach how to build a Vec3 from Lua
    //        // sol::call_constructor,
    //        sol::factories(
    //            make_vec3_f32_zero, make_vec3_f32
    //        ),
    //        // 2. PROPERTIES: We use lambdas to call the correct function x()
    //        "x", sol::property(
    //            [](const tasy::vec3_f32& v) -> float { return v.x(); }, // Getter
    //            [](tasy::vec3_f32& v, float val) { v.x() = val; } // Setter
    //        ),
    //        "y", sol::property(
    //            [](const tasy::vec3_f32& v) -> float { return v.y(); },
    //            [](tasy::vec3_f32& v, float val) { v.y() = val; }
    //        ),
    //        "z", sol::property(
    //            [](const tasy::vec3_f32& v) -> float { return v.z(); },
    //            [](tasy::vec3_f32& v, float val) { v.z() = val; }
    //        )
    //    );
    //    binder.register_usertype<tasy::vec4_f32>("Vec4",
    //        // 1. FACTORY: teach how to build a Vec4 from Lua
    //        // sol::call_constructor,
    //        sol::factories(
    //            make_vec4_f32_zero, make_vec4_f32
    //        ),
    //        // 2. PROPERTIES: We use lambdas to call the correct function x()
    //        "x", sol::property(
    //            [](const tasy::vec4_f32& v) -> float { return v.x(); }, // Getter
    //            [](tasy::vec4_f32& v, float val) { v.x() = val; } // Setter
    //        ),
    //        "y", sol::property(
    //            [](const tasy::vec4_f32& v) -> float { return v.y(); },
    //            [](tasy::vec4_f32& v, float val) { v.y() = val; }
    //        ),
    //        "z", sol::property(
    //            [](const tasy::vec4_f32& v) -> float { return v.z(); },
    //            [](tasy::vec4_f32& v, float val) { v.z() = val; }
    //        ),
    //        "w", sol::property(
    //            [](const tasy::vec4_f32& v) -> float { return v.w(); },
    //            [](tasy::vec4_f32& v, float val) { v.w() = val; }
    //        )
    //    );
    //}
    //static void register_engine_types_quaternion(tasy::lua_user &binder) {
    //    binder.register_usertype<tasy::quaternion_f32>("Quaternion",
    //        // 1. FACTORY: teach how to build a Quaternion from Lua
    //        // sol::call_constructor,
    //        sol::factories(
    //            make_quaternion_identity, make_quaternion,
    //            quaternion_from_axis_angle, quaternion_look_z_up_lh, quaternion_look_z_up_rh
    //        ),
    //        // 2. PROPERTIES: We use lambdas to call the correct function x()
    //        "i", sol::property(
    //            [](const tasy::quaternion_f32& q) -> float { return q.i; }, // Getter
    //            [](tasy::quaternion_f32& q, float val) { q.i = val; } // Setter
    //        ),
    //        "j", sol::property(
    //            [](const tasy::quaternion_f32& q) -> float { return q.j; },
    //            [](tasy::quaternion_f32& q, float val) { q.j = val; }
    //        ),
    //        "k", sol::property(
    //            [](const tasy::quaternion_f32& q) -> float { return q.k; },
    //            [](tasy::quaternion_f32& q, float val) { q.k = val; }
    //        ),
    //        "r", sol::property(
    //            [](const tasy::quaternion_f32& q) -> float { return q.r; },
    //            [](tasy::quaternion_f32& q, float val) { q.r = val; }
    //        )
    //    );
    //}
    //static void register_engine_types_enum(tasy::lua_user &binder) {
    //    binder.register_enum_readonly("LightTypes",
    //        "point", tasy::light::types::LT_POINT,
    //        "directional", tasy::light::types::LT_DIRECTIONAL,
    //        "spotlight", tasy::light::types::LT_SPOTLIGHT,
    //        "rectlight", tasy::light::types::LT_RECLIGHT
    //    );
    //    binder.register_enum_readonly("EmitterType",
    //        "point", tasy::particle_generator::emitter_type::et_point,
    //        "box", tasy::particle_generator::emitter_type::et_box,
    //        "cylinder", tasy::particle_generator::emitter_type::et_cylinder,
    //        "ellipsoid", tasy::particle_generator::emitter_type::et_ellipsoid,
    //        "hollow_ellipsoid", tasy::particle_generator::emitter_type::et_hollow_ellipsoid,
    //        "ring", tasy::particle_generator::emitter_type::et_ring
    //    );
    //    binder.register_enum_readonly("ParticleType",
    //        "soft_circle", tasy::particle_generator::particle_type::PT_SOFT_CIRCLE,
    //        "hard_circle", tasy::particle_generator::particle_type::PT_HARD_CIRCLE,
    //        "star", tasy::particle_generator::particle_type::PT_STAR,
    //        "square", tasy::particle_generator::particle_type::PT_SQUARE,
    //        "smoke", tasy::particle_generator::particle_type::PT_SMOKE
    //    );
    //    binder.register_enum_readonly("SpeakerFlags",
    //        "point", tasy::speaker::speaker_flags::speaker_flags_none,
    //        "mute", tasy::speaker::speaker_flags::speaker_flags_mute,
    //        "loop", tasy::speaker::speaker_flags::speaker_flags_loop,
    //        "dimensional", tasy::speaker::speaker_flags::speaker_flags_three_dimensional
    //    );
    //}
    //
    //void register_engine_types(tasy::lua_user &binder) {
    //    register_engine_types_vector(binder);
    //    register_engine_types_quaternion(binder);
    //    register_engine_types_enum(binder);
    //}

    void register_engine_components(tasy::engine &engine) {
        engine.register_component<position>();
        engine.register_component<orientation>();
        engine.register_component<scale>();

        engine.register_component<rendering_entity>();
        engine.register_component<aabb>();

        engine.register_component<world_image>();
        engine.register_component<camera>();
        engine.register_component<light>();
        engine.register_component<particle_generator>();
        engine.register_component<node>();

        engine.register_component<button>();
        engine.register_component<image2d>();
        engine.register_component<uitext>();
        engine.register_component<rect>();

        engine.register_component<speaker>();
        engine.register_component<speaker_core>();
        engine.register_component<speaker_spatial>();
        engine.register_component<bank>();
        engine.register_component<event>();
        engine.register_component<listener>();

        engine.register_component<velocity>();
        engine.register_component<acceleration>();

        engine.register_component<rigidbody_static>();
        engine.register_component<rigidbody_dynamic>();
        engine.register_component<rigidbody_kinematic>();

        engine.register_component<physics_material>();

        engine.register_component<collider_autofit>();
        engine.register_component<collider_box>();
        engine.register_component<collider_sphere>();
        engine.register_component<collider_capsule>();

        engine.register_component<sensor_fit_with_offset>();
        engine.register_component<sensor_box>();
        engine.register_component<sensor_sphere>();
        engine.register_component<sensor_capsule>();
        engine.register_component<collision>();
    }
}