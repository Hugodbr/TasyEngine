#include "tasy_lua_user.hpp"

#include <tasy_lua_binder.hpp>
#include "tasy_engine.hpp"

// void tasy::lua_user::initialize_general_component_lua(tasy::engine* engine) {

//     //______________VEC3______________

//         // Vec3 is complicated... the components are functions.
//         // teach the vec to Lua (With Factories and Properties for dodge the overloads)
//     lua_state.value().new_usertype<tasy::vec3_f32>("Vec3",

//         // 1. FACTORY: teach how to build a Vec3 from Lua
//         sol::call_constructor, sol::factories(
//             []() { return tasy::vec3_f32{0,0,0}; },
//             [](float x, float y, float z) { return tasy::vec3_f32{ x, y, z }; }
//         ),

//         // 2. PROPERTIES: We use lambdas to call the correct function x()
//         "x", sol::property(
//             [](const tasy::vec3_f32& v) -> float { return v.x(); }, // Getter
//             [](tasy::vec3_f32& v, float val) { v.x() = val; } // Setter
//         ),
//         "y", sol::property(
//             [](const tasy::vec3_f32& v) -> float { return v.y(); },
//             [](tasy::vec3_f32& v, float val) { v.y() = val; }
//         ),
//         "z", sol::property(
//             [](const tasy::vec3_f32& v) -> float { return v.z(); },
//             [](tasy::vec3_f32& v, float val) { v.z() = val; }
//         )
//     );
//     lua_state.value().new_usertype<tasy::vec4_f32>("Vec4",

//         // 1. FACTORY: teach how to build a Vec3 from Lua
//         sol::call_constructor, sol::factories(
//             []() { return tasy::vec4_f32{0,0,0,0}; },
//             [](float x, float y, float z, float w) { return tasy::vec4_f32{ x, y, z, w }; }
//         ),

//         // 2. PROPERTIES: We use lambdas to call the correct function x()
//         "x", sol::property(
//             [](const tasy::vec4_f32& v) -> float { return v.x(); }, // Getter
//             [](tasy::vec4_f32& v, float val) { v.x() = val; } // Setter
//         ),
//         "y", sol::property(
//             [](const tasy::vec4_f32& v) -> float { return v.y(); },
//             [](tasy::vec4_f32& v, float val) { v.y() = val; }
//         ),
//         "z", sol::property(
//             [](const tasy::vec4_f32& v) -> float { return v.z(); },
//             [](tasy::vec4_f32& v, float val) { v.z() = val; }
//         ),
//         "w", sol::property(
//             [](const tasy::vec4_f32& v) -> float { return v.w(); },
//             [](tasy::vec4_f32& v, float val) { v.w() = val; }
//         )
//     );
//     lua_state.value().new_usertype<tasy::vec2_f32>("Vec2",

//         // 1. FACTORY: teach how to build a Vec3 from Lua
//         sol::call_constructor, sol::factories(
//             []() { return tasy::vec2_f32{0,0}; },
//             [](float x, float y) { return tasy::vec2_f32{ x, y }; }
//         ),

//         // 2. PROPERTIES: We use lambdas to call the correct function x()
//         "x", sol::property(
//             [](const tasy::vec2_f32& v) -> float { return v.x(); }, // Getter
//             [](tasy::vec2_f32& v, float val) { v.x() = val; } // Setter
//         ),
//         "y", sol::property(
//             [](const tasy::vec2_f32& v) -> float { return v.y(); },
//             [](tasy::vec2_f32& v, float val) { v.y() = val; }
//         )
//     );
//     lua_state.value().new_usertype<tasy::panel>("Panel",
//         sol::call_constructor, sol::factories(
//             [engine]() {return engine->add_new_panel(); },
//             [engine](bool visible) { return engine->add_new_panel(visible); }
//         )
//     );
//     //______________Position______________

//     lua_state.value().new_usertype<tasy::position>("Position",
//         sol::constructors<decltype(tasy::make_position_default), tasy::position(tasy::vec3_f32)>(),
//         "pos", &tasy::position::pos,
//         "make_position_default", &tasy::make_position_default
//     );

//     // We regestry wirh a Lambda that call the engine
//     lua_component_registry.register_component_type<tasy::position>("position",
//         [engine](tasy::entity ent, tasy::position data) {
//             // this call our function whith the special engine logic
//             engine->add_component<tasy::position>(ent, data);
//         }
//     );

//     //______________Orientation______________

//     // We registry th orientation
//     lua_state.value().new_usertype<tasy::orientation>("Orientation",
//         sol::constructors<decltype(tasy::make_orientation_default)>(),
//         "make_orientation_default", &tasy::make_orientation_default
//     );
//     lua_component_registry.register_component_type<tasy::orientation>("orientation",
//         [engine](tasy::entity ent, tasy::orientation data) {
//             engine->add_component<tasy::orientation>(ent, data);
//         }
//     );

//     //______________scale______________

//     lua_state.value().new_usertype<tasy::scale>("Scale",
//         sol::constructors<decltype(tasy::make_scale_default), tasy::scale(tasy::vec3_f32)>(),
//         "scale", &tasy::scale::scale,
//         "make_scale_default", &tasy::make_scale_default
//     );

//     lua_component_registry.register_component_type<tasy::scale>("scale",
//         [engine](tasy::entity ent, tasy::scale data) {
//             engine->add_component<tasy::scale>(ent, data);
//         }
//     );

//     //______________Rendering_Entity______________

//     // Register RenderingEntity(Use an struct)
//         // Define a temporal struct just to reed the string from lua
//     struct LuaRenderingProxy { std::string mesh_name; };

//     lua_state.value().new_usertype<LuaRenderingProxy>("RenderingEntity",
//         sol::constructors<LuaRenderingProxy(std::string)>(),
//         "mesh_name", &LuaRenderingProxy::mesh_name
//     );

//     lua_component_registry.register_component_type<LuaRenderingProxy>("rendering_entity",
//         [engine](tasy::entity ent, LuaRenderingProxy data) {
//             // use de lua string to call the ogre function
//             // engine->add_component<tasy::rendering_entity>(ent, data.mesh_name);
//             (void)engine;
//             (void)ent;
//             (void)data;
//             tasy::unimplemented_fail(
//                 "uimplemented: missing mesh_id as first argument to rendering_entity constructor"
//             );
//         }
//     );
//     struct LuaRenderingWorldImageProxy { std::string png_name; };

//     lua_state.value().new_usertype<LuaRenderingWorldImageProxy>("WorldImage",
//         sol::constructors<LuaRenderingWorldImageProxy(std::string)>(),
//         "mesh_name", &LuaRenderingWorldImageProxy::png_name
//     );

//     lua_component_registry.register_component_type<LuaRenderingWorldImageProxy>("world_image",
//         [engine](tasy::entity ent, LuaRenderingWorldImageProxy data) {
//             // use de lua string to call the ogre function
//             //engine->add_component<tasy::world_image>(ent, data.png_name);
//             (void)engine; (void)ent; (void)data;
//             tasy::unimplemented_fail("migration");
//         }
//     );

//     //______________Light______________
//     // Register the light (Proxy to the color, distance and type)
//     struct Lua_Light_Proxy {
//         tasy::light::types type;
//         tasy::vec3_f32 color;
//         float distance;
//     };
//     lua_state.value().new_enum("LightTypes",
//         "point", tasy::light::types::LT_POINT,
//         "directional", tasy::light::types::LT_DIRECTIONAL,
//         "spotlight", tasy::light::types::LT_SPOTLIGHT,
//         "rectlight", tasy::light::types::LT_RECLIGHT
//     );
//     lua_state.value().new_usertype<Lua_Light_Proxy>("Light",
//         sol::constructors<decltype(tasy::make_light_default),Lua_Light_Proxy(tasy::light::types, tasy::vec3_f32, float)>(),
//         "make_light_default", &tasy::make_light_default,
//         "type", &Lua_Light_Proxy::type,
//         "color", &Lua_Light_Proxy::color,
//         "distance", &Lua_Light_Proxy::distance
//     );
//     lua_component_registry.register_component_type<Lua_Light_Proxy>("light",
//         [engine](tasy::entity ent, Lua_Light_Proxy data) {
//             (void)engine;
//             (void)ent;
//             (void)data;
//             // Cast the Lua int to an stric enum of C++
//             tasy::unimplemented_fail(
//                 "uimplemented: missing light_id as first argument to light constructor"
//             );
//             //engine->add_component<tasy::light>(
//             //    ent,
//             //    tasy::light_id_t{(std::numeric_limits<tasy::light_id_t>::max)()}, (tasy::light::types)data.type, data.color, data.distance
//             //);
//         }
//     );


//     //______________Particle_Generator______________
//     lua_state.value().new_enum("EmitterType",
//         "point", tasy::particle_generator::emitter_type::et_point,
//         "box", tasy::particle_generator::emitter_type::et_box,
//         "cylinder", tasy::particle_generator::emitter_type::et_cylinder,
//         "ellipsoid", tasy::particle_generator::emitter_type::et_ellipsoid,
//         "hollow_ellipsoid", tasy::particle_generator::emitter_type::et_hollow_ellipsoid,
//         "ring", tasy::particle_generator::emitter_type::et_ring
//     );
//     lua_state.value().new_enum("ParticleType",
//         "soft_circle", tasy::particle_generator::particle_type::PT_SOFT_CIRCLE,
//         "hard_circle", tasy::particle_generator::particle_type::PT_HARD_CIRCLE,
//         "star", tasy::particle_generator::particle_type::PT_STAR,
//         "square", tasy::particle_generator::particle_type::PT_SQUARE,
//         "smoke", tasy::particle_generator::particle_type::PT_SMOKE
//     );

//     // We registry th orientation
//     lua_state.value().new_usertype<tasy::particle_generator>("ParticleGenerator",
//         sol::constructors<decltype(tasy::make_particle_generator_default)>(),
//         "make_particle_generator_default", &tasy::make_particle_generator_default,
//         "emitter_type", &tasy::particle_generator::type,
//         "particle_type", &tasy::particle_generator::particle_type,
//         "active", &tasy::particle_generator::active,
//         "quota", &tasy::particle_generator::quota,
//         "particle_size", &tasy::particle_generator::particle_size,
//         "emision_direction", &tasy::particle_generator::emision_direction,
//         "particles_initial_velocity", &tasy::particle_generator::particles_initial_velocity,
//         "angle", &tasy::particle_generator::angle,
//         "particles_per_second", &tasy::particle_generator::particles_per_second,
//         "time_to_live", &tasy::particle_generator::time_to_live,
//         "start_spectrum_initial_color", &tasy::particle_generator::start_spectrum_initial_color,
//         "end_spectrum_initial_color", &tasy::particle_generator::end_spectrum_initial_color,
//         "force_for_particles_per_second", &tasy::particle_generator::force_for_particles_per_second,
//         "colour_change_per_second", &tasy::particle_generator::colour_change_per_second,
//         "particle_min_initial_size", &tasy::particle_generator::particle_min_initial_size,
//         "particle_max_initial_size", &tasy::particle_generator::particle_max_initial_size,
//         "particle_scale_per_second", &tasy::particle_generator::particle_scale_per_second,
//         "particle_min_rotation_speed", &tasy::particle_generator::particle_min_rotation_speed,
//         "particle_max_rotation_speed", &tasy::particle_generator::particle_max_rotation_speed,
//         "particle_generates_with_random_rotation", &tasy::particle_generator::particle_generates_with_random_rotation
//     );


//     // We register wirh a Lambda that call the engine
//     lua_component_registry.register_component_type<tasy::particle_generator>("particle_generator",
//         [engine](tasy::entity ent, tasy::particle_generator data) {
//             (void)engine;
//             (void)ent;
//             (void)data;
//             // this call our function whith the special engine logic
//             // engine->add_component<tasy::particle_generator>(ent, data);
//             tasy::unimplemented_fail(
//                 "uimplemented: missing particle_generator_id as first argument to particle_generator constructor"
//             );
//         }
//     );

//     //______________Camera______________

//     // Register the camera
//     struct LuaCameraProxy {
//         float fov;
//         float near_plane_distance;
//         float far_plane_distance;
//     };
//     lua_state.value().new_usertype<LuaCameraProxy>("Camera",
//         sol::constructors<decltype(tasy::make_camera_default), LuaCameraProxy(float, float, float)>(),
//         "make_camera_default", &tasy::make_camera_default,
//         "fov", &LuaCameraProxy::fov,
//         "near_plane_distance", &LuaCameraProxy::near_plane_distance,
//         "far_plane_distance", &LuaCameraProxy::far_plane_distance
//     );
//     lua_component_registry.register_component_type<LuaCameraProxy>("camera",
//         [engine](tasy::entity ent, LuaCameraProxy data) {
//             (void)engine;
//             (void)ent;
//             (void)data;
//             tasy::unimplemented_fail(
//                 "uimplemented: missing camera_id as first argument to camera constructor"
//             );
//             //engine->add_component<tasy::camera>(
//             //    ent,
//             //    tasy::camera_id_t{(std::numeric_limits<tasy::camera_id_t>::max)()},
//             //    data.fov, data.near_plane_distance, data.far_plane_distance
//             //);
//         }
//     );

// }

// void tasy::lua_user::initialize_audio_component_lua(tasy::engine* engine) {
//     //______________Speaker______________
//     lua_state.value().new_usertype<tasy::speaker>("Speaker",
//         sol::constructors<decltype(tasy::make_speaker), decltype(tasy::make_speaker_default)>(),
//         //"sound_name", &tasy::speaker::sound_name,
//         //"flags", &tasy::speaker::flags,
//         "make_speaker", &tasy::make_speaker,
//         "make_speaker_default", &tasy::make_speaker_default
//     );
//     lua_state.value().new_enum("SpeakerFlags",
//         "point", tasy::speaker::speaker_flags::speaker_flags_none,
//         "mute", tasy::speaker::speaker_flags::speaker_flags_mute,
//         "loop", tasy::speaker::speaker_flags::speaker_flags_loop,
//         "dimensional", tasy::speaker::speaker_flags::speaker_flags_three_dimensional
//     );
//     lua_component_registry.register_component_type<tasy::speaker>("speaker",
//         [engine](tasy::entity ent, tasy::speaker data) {
//             // engine->add_component<tasy::speaker>(ent, data);
//             (void)engine;
//             (void)ent;
//             (void)data;
//             tasy::unimplemented_fail(
//                 "uimplemented: migration, adjust how to construct a speaker, call `add_component_bundle_speaker` instead of `add_component`, needs a speaker_core as second argument"
//             );
//         }
//     );

//     //Speaker_core and Speaker_spatial is add automatically so we don't need to parse

//     //______________Bank______________


//     lua_state.value().new_usertype<tasy::bank>("Bank",
//         sol::constructors<decltype(tasy::make_bank_default)>()
//     );

//     lua_component_registry.register_component_type<tasy::bank>("bank",
//         [engine](tasy::entity ent, tasy::bank data) {
//             // engine->add_component<tasy::bank>(ent, data);
//             (void)engine;
//             (void)ent;
//             (void)data;
//             tasy::unimplemented_fail(
//                 "uimplemented: migration, adjust how to construct a bank, call `add_component_bank` instead of `add_component`"
//             );
//         }
//     );


//     //______________Event______________
//     lua_state.value().new_usertype<tasy::event>("Event",
//         sol::constructors<decltype(tasy::make_event_default)>()
//     );

//     lua_component_registry.register_component_type<tasy::event>("event",
//         [engine](tasy::entity ent, tasy::event data) {
//             engine->add_component<tasy::event>(ent, data);
//         }
//     );

//     //______________Listener______________

//     lua_state.value().new_usertype<tasy::listener>("Listener",
//         sol::constructors<tasy::listener()>()
//     );

//     lua_component_registry.register_component_type<tasy::listener>("listener",
//         [engine](tasy::entity ent, tasy::listener data) {
//             engine->add_component<tasy::listener>(ent, data);
//         }
//     );
// }

// void tasy::lua_user::initialize_UI_component_lua(tasy::engine* engine)
// {
//     //______________Button______________
//     struct adding_button_text_struct {
//         tasy::panel pan;
//         std::string idle_image;
//         std::string hover_image;
//         std::string pressed_image;
//         bool visible;
//         bool center;
//         tasy::vec2_f32 pos;
//         tasy::vec2_f32 size;
//     };
//     lua_state.value().new_usertype<adding_button_text_struct>("Button",
//         sol::constructors<adding_button_text_struct()>(),
//         "panel", &adding_button_text_struct::pan,
//         "idle_image", &adding_button_text_struct::idle_image,
//         "hover_image", &adding_button_text_struct::hover_image,
//         "pressed_image", &adding_button_text_struct::pressed_image,
//         "visible", &adding_button_text_struct::visible,
//         "center", &adding_button_text_struct::center,
//         "pos", &adding_button_text_struct::pos,
//         "size", &adding_button_text_struct::size
//     );
//     lua_component_registry.register_component_type<adding_button_text_struct>("button",
//         [engine](tasy::entity ent, adding_button_text_struct data)
//         {
//             (void)engine;
//             tasy::panel scene_id = data["scene_id"];
//             std::string default_image = data["default_image"];
//             std::string hovering_image = data["hovering_image"];
//             std::string clicked_image = data["clicked_image"];
//             bool visible = data.get_or("visible", true);
//             (void)ent;
//             (void)scene_id;
//             (void)default_image;
//             (void)hovering_image;
//             (void)clicked_image;
//             (void)visible;

//             //ExtraParameters
//             tasy::unimplemented_fail(
//                 "uimplemented: migration, adjust how to construct a button"
//             );
//             //if (data["pos"].valid() && data["size"].valid()) {
//             //    tasy::vec2_f32 pos = data["pos"];
//             //    tasy::vec2_f32 size = data["size"];
//             //    bool center = data.get_or("center", false);
//             //    (void)pos;
//             //    (void)size;
//             //    (void)center;

//             //    // FIXME: bring back, adjusted!
//             //    // engine->add_component<tasy::button>(
//             //    //     ent,
//             //    //     tasy::button_id_t{(std::numeric_limits<tasy::button_id_t>::max)()},
//             //    //     scene_id,
//             //    //     default_image,
//             //    //     hovering_image,
//             //    //     clicked_image,
//             //    //     pos,
//             //    //     size,
//             //    //     visible,
//             //    //     center
//             //    // );
//             //}
//             //else {
//             //    // FIXME: bring back, adjusted!
//             //    // engine->add_component<tasy::button>(
//             //    //     ent,
//             //    //     scene_id,
//             //    //     default_image,
//             //    //     hovering_image,
//             //    //     clicked_image,
//             //    //     visible
//             //    // );
//             //}

//         }
//     );

//     //______________Image2D______________
//     struct adding_image2d_text_struct {
//         tasy::panel pan;
//         std::string image_path;
//         bool visible;
//         bool center;
//         tasy::vec2_f32 pos;
//         tasy::vec2_f32 size;
//     };
//     lua_state.value().new_usertype<adding_image2d_text_struct>("Image2D",
//         sol::constructors<adding_image2d_text_struct()>(),
//         "panel", &adding_image2d_text_struct::pan,
//         "image_path", &adding_image2d_text_struct::image_path,
//         "visible", &adding_image2d_text_struct::visible,
//         "center", &adding_image2d_text_struct::center,
//         "pos", &adding_image2d_text_struct::pos,
//         "size", &adding_image2d_text_struct::size
//     );

//     lua_state.value().new_usertype<tasy::image2d>("Image2d");


//     lua_component_registry.register_component_type<sol::table>("image2d",
//         [engine](tasy::entity ent, sol::table data) {
//             (void)engine;
//             tasy::panel scene_id = data["scene_id"];
//             std::string image_name = data["image_name"];

//             bool visible = data.get_or("visible", true);
//             (void)ent;
//             (void)scene_id;
//             (void)image_name;
//             (void)visible;

//             //ExtraParameters
//             tasy::unimplemented_fail(
//                 "uimplemented: migration, adjust how to construct an image2d"
//             );
//             //if (data["pos"].valid() && data["size"].valid()) {
//             //    tasy::vec2_f32 pos = data["pos"];
//             //    tasy::vec2_f32 size = data["size"];
//             //    bool center = data.get_or("center", false);
//             //    (void)pos;
//             //    (void)size;
//             //    (void)center;
//             //    
//             //    // engine->add_component<tasy::image2d>(
//             //    //     ent,
//             //    //     scene_id,
//             //    //     image_name,
//             //    //     pos,
//             //    //     size,
//             //    //     visible,
//             //    //     center
//             //    // );
//             //}
//             //else {
//             //    // engine->add_component<tasy::image2d>(
//             //    //     ent,
//             //    //     scene_id,
//             //    //     image_name,
//             //    //     visible
//             //    // );
//             //}


//         }
//     );

//     struct adding_ui_text_struct {
//         tasy::panel pan;
//         float char_height;
//         std::string text;
//         std::string font_path;
//         tasy::vec4_f32 color;
//         bool visible;
//         bool center;
//         tasy::vec2_f32 pos;
//         tasy::vec2_f32 size;
//     };

//     lua_state.value().new_usertype<adding_ui_text_struct>("UIText",
//         sol::constructors<adding_ui_text_struct()>(),
//         "panel", &adding_ui_text_struct::pan,
//         "char_height", &adding_ui_text_struct::char_height,
//         "text", &adding_ui_text_struct::text,
//         "font_path", &adding_ui_text_struct::font_path,
//         "color", &adding_ui_text_struct::color,
//         "visible", &adding_ui_text_struct::visible,
//         "center", &adding_ui_text_struct::center,
//         "pos", &adding_ui_text_struct::pos,
//         "size", &adding_ui_text_struct::size
//     );

//     lua_component_registry.register_component_type<adding_ui_text_struct>("uitext",
//         [engine](tasy::entity ent, adding_ui_text_struct data) {

//             tasy::uitext uitxt = tasy::uitext{
//                     data.text,
//                     data.font_path,
//                     data.char_height,
//                     data.color,
//                     data.visible
//             };

//             engine->add_component<tasy::uitext>(
//                 ent,
//                 data.pan,
//                 uitxt,
//                 data.pos,
//                 data.size,
//                 data.visible,
//                 data.center
//             );
//         }
//     );
// }

// void tasy::lua_user::initialize_physics_component_lua(tasy::engine* engine)
// {
//     //______________RB_Static______________

//     lua_state.value().new_usertype<tasy::rigidbody_static>("Rigidbody_static",
//         sol::constructors<decltype(tasy::make_rigidbody_static_default)>(),
//         "make_rb_static_default", &tasy::make_rigidbody_static_default
//     );

//     lua_component_registry.register_component_type<tasy::rigidbody_static>("rigidbody_static",
//         [engine](tasy::entity ent, tasy::rigidbody_static data) {
//             engine->add_component<tasy::rigidbody_static>(ent, data);
//         }
//     );

//     //______________Velocity______________

//     lua_state.value().new_usertype<tasy::velocity>("Velocity",
//         sol::constructors<decltype(tasy::make_velocity_default),tasy::velocity(tasy::vec3_f32, tasy::vec3_f32, tasy::vec3_f32)>(),
//         "make_velocity_default", &tasy::make_velocity_default,
//         "linear", &tasy::velocity::linear,
//         "angular_body", &tasy::velocity::angular_body,
//         "angular_world", &tasy::velocity::angular_world
//     );

//     lua_component_registry.register_component_type<tasy::velocity>("velocity",
//         [engine](tasy::entity ent, tasy::velocity data) {
//             engine->add_component<tasy::velocity>(ent, data);
//         }
//     );

//     lua_state.value().new_usertype<tasy::acceleration>("Acceleration",
//         sol::constructors<decltype(tasy::make_acceleration_default), tasy::acceleration(tasy::vec3_f32, tasy::vec3_f32, tasy::vec3_f32)>(),
//         "make_acceleration_default", &tasy::make_acceleration_default,
//         "linear", &tasy::acceleration::linear,
//         "angular_body", &tasy::acceleration::angular_body,
//         "angular_world", &tasy::acceleration::angular_world
//     );

//     lua_component_registry.register_component_type<tasy::acceleration>("acceleration",
//         [engine](tasy::entity ent, tasy::acceleration data) {
//             engine->add_component<tasy::acceleration>(ent, data);
//         }
//     );

//     //______________RB_Dynamic______________

//     lua_state.value().new_usertype<tasy::rigidbody_dynamic>("Rigidbody_dynamic",
//         sol::constructors<decltype(tasy::make_rigidbody_dynamic_default), tasy::rigidbody_dynamic(float,float,float,float,float)>(),
//         "make_rb_dynamic_default", &tasy::make_rigidbody_dynamic_default,
//         "mass", &tasy::rigidbody_dynamic::mass,
//         "linear_damping_coef", &tasy::rigidbody_dynamic::linear_damping_coef,
//         "angular_damping_coef", &tasy::rigidbody_dynamic::angular_damping_coef,
//         "max_linear_velocity", &tasy::rigidbody_dynamic::max_linear_velocity,
//         "max_angular_velocity", &tasy::rigidbody_dynamic::max_angular_velocity
//     );

//     lua_component_registry.register_component_type<tasy::rigidbody_dynamic>("rigidbody_dynamic",
//         [engine](tasy::entity ent, tasy::rigidbody_dynamic data) {
//             engine->add_component<tasy::rigidbody_dynamic>(ent, data);
//         }
//     );

//     //______________RB_Kinematic______________
//     lua_state.value().new_usertype<tasy::rigidbody_kinematic>("Rigidbody_kinematic",
//         sol::constructors<
//         decltype(make_rigidbody_kinematic_default),
//         tasy::rigidbody_kinematic(
//             float,
//             float,
//             float,
//             float
//         )>(),
//         "make_rb_kinematic_default", &tasy::make_rigidbody_kinematic_default,
//         "linear_damping_coef", &tasy::rigidbody_kinematic::linear_damping_coef,
//         "angular_damping_coef", &tasy::rigidbody_kinematic::angular_damping_coef,
//         "max_linear_velocity", &tasy::rigidbody_kinematic::max_linear_velocity,
//         "max_angular_velocity", &tasy::rigidbody_kinematic::max_angular_velocity
//     );


//     lua_component_registry.register_component_type<tasy::rigidbody_kinematic>("rigidbody_kinematic",
//         [engine](tasy::entity ent, tasy::rigidbody_kinematic data) {
//             engine->add_component<tasy::rigidbody_kinematic>(ent, data);
//         }
//     );

//     //______________Box_Collider______________

//     lua_state.value().new_usertype<tasy::collider_box>("Collider_box",
//         sol::constructors<decltype(tasy::make_collider_box_default), tasy::collider_box(vec3_f32)>(),
//         "make_collider_box_default", &tasy::make_collider_box_default,
//         "half_extents", &tasy::collider_box::half_extends
//     );

//     lua_component_registry.register_component_type<tasy::collider_box>("collider_box",
//         [engine](tasy::entity ent, tasy::collider_box data) {
//             engine->add_component<tasy::collider_box>(ent, data);// , data);
//         }
//     );

//     //______________Sphere_Collider______________

//     lua_state.value().new_usertype<tasy::collider_sphere>("Collider_sphere",
//         sol::constructors<decltype(tasy::make_collider_sphere_default),tasy::collider_sphere(float)>(),
//         "make_collider_sphere_default", &tasy::make_collider_sphere_default,
//         "radius", &tasy::collider_sphere::radius
//     );

//     lua_component_registry.register_component_type<tasy::collider_sphere>("collider_sphere",
//         [engine](tasy::entity ent, tasy::collider_sphere data) {
//             engine->add_component<tasy::collider_sphere>(ent, data);// , data);
//         }
//     );

//     //______________Capsule_Collider______________

//     lua_state.value().new_usertype<tasy::collider_capsule>("Collider_capsule",
//         sol::constructors<decltype(tasy::make_collider_capsule_default),tasy::collider_capsule(float, float)>(),
//         "make_collider_capsule_default", &tasy::make_collider_capsule_default,
//         "radius", &tasy::collider_capsule::radius,
//         "half_height", &tasy::collider_capsule::half_height
//     );

//     lua_component_registry.register_component_type<tasy::collider_capsule>("collider_capsule",
//         [engine](tasy::entity ent, tasy::collider_capsule data) {
//             engine->add_component<tasy::collider_capsule>(ent, data);
//         }
//     );

//     //______________Box_Sensor______________

//     lua_state.value().new_usertype<tasy::sensor_box>("Sensor_box",
//         sol::constructors<decltype(tasy::make_sensor_box_default),tasy::sensor_box(tasy::vec3_f32)>(),
//         "make_sensor_box_default", &tasy::make_sensor_box_default,
//         "half_extends", &tasy::sensor_box::half_extends
//     );

//     lua_component_registry.register_component_type<tasy::sensor_box>("sensor_box",
//         [engine](tasy::entity ent, tasy::sensor_box data) {
//             engine->add_component<tasy::sensor_box>(ent, data);
//         }
//     );

//     //______________Sphere_Sensor______________

//     lua_state.value().new_usertype<tasy::sensor_sphere>("Sensor_sphere",
//         sol::constructors<decltype(tasy::make_sensor_sphere_default),tasy::sensor_sphere(float)>(),
//         "make_sensor_sphere_default", &tasy::make_sensor_sphere_default,
//         "radius", &tasy::sensor_sphere::radius
//     );

//     lua_component_registry.register_component_type<tasy::sensor_sphere>("sensor_sphere",
//         [engine](tasy::entity ent, tasy::sensor_sphere data) {
//             engine->add_component<tasy::sensor_sphere>(ent, data);
//         }
//     );

//     //______________Capsule_Sensor______________

//     lua_state.value().new_usertype<tasy::sensor_capsule>("Sensor_capsule",
//         sol::constructors<decltype(tasy::make_sensor_capsule_default),tasy::sensor_capsule(float,float)>(),
//         "make_sensor_capsule_default", &tasy::make_sensor_capsule_default,
//         "radius", &tasy::sensor_capsule::radius,
//         "half_height", &tasy::sensor_capsule::half_height
//     );

//     lua_component_registry.register_component_type<tasy::sensor_capsule>("sensor_capsule",
//         [engine](tasy::entity ent, tasy::sensor_capsule data) {
//             engine->add_component<tasy::sensor_capsule>(ent, data);
//         }
//     );

//     //_____________MATERIAL____________________
//     lua_state.value().new_usertype<tasy::physics_material>("Physics_material",
//         sol::constructors<decltype(tasy::make_material_default), tasy::physics_material(float, float, float)>(),
//         "static_friction", &tasy::physics_material::static_friction,
//         "dynamic_friction", &tasy::physics_material::dynamic_friction,
//         "restitution", &tasy::physics_material::restitution,
//         "make_material_default", &tasy::make_material_default
//     );
//     lua_component_registry.register_component_type<tasy::physics_material>("physics_material",
//         [engine](tasy::entity ent, tasy::physics_material data) {
//             engine->add_component<tasy::physics_material>(ent, data);
//         }
//     );

//     //______________AABB______________

//     lua_state.value().new_usertype<tasy::aabb>("AABB",
//         sol::constructors<tasy::aabb()>()
//     );

//     lua_component_registry.register_component_type<tasy::aabb>("aabb",
//         [engine](tasy::entity ent, tasy::aabb data) {
//             engine->add_component<tasy::aabb>(ent, data);
//         }
//     );

//     //______________Collider fit______________

//     lua_state.value().new_usertype<tasy::collider_autofit>("ColliderAuto",
//         sol::constructors<tasy::collider_autofit()>()
//     );

//     lua_component_registry.register_component_type<tasy::collider_autofit>("collider_auto",
//         [engine](tasy::entity ent, tasy::collider_autofit data) {
//             engine->add_component<tasy::collider_autofit>(ent, data);
//         }
//     );

//     //______________Sensor fit______________

//     lua_state.value().new_usertype<tasy::sensor_fit_with_offset>("SensorAuto",
//         sol::constructors<tasy::sensor_fit_with_offset()>()
//     );

//     lua_component_registry.register_component_type<tasy::sensor_fit_with_offset>("sensor_auto",
//         [engine](tasy::entity ent, tasy::sensor_fit_with_offset data) {
//             engine->add_component<tasy::sensor_fit_with_offset>(ent, data);
//         }
//     );
// }

bool tasy::lua_user::init(tasy::engine* engine) {
    if (!tasy::LuaBinder::init_lua(lua_state.value()))
        return false;

    initialize_engine_component_lua(engine);
    return true;
}

void tasy::lua_user::initialize_engine_component_lua(tasy::engine* engine)
{
    (void)engine;
    // initialize_general_component_lua(engine);

    // initialize_audio_component_lua(engine);

    // initialize_UI_component_lua(engine);

    // initialize_physics_component_lua(engine);

    // //initialize the instantiate function

    // lua_state.value().set_function("instantiate", [this](tasy::engine* engine, const std::string& path) {
    //     return instantiate(engine, path);
    //     });

}

void tasy::lua_user::load_level(tasy::engine* engine, const std::string& level)
{
    unload_level(engine);

    sol::table nivel_data = lua_state.value().script_file(level);

    for (auto& pair : nivel_data) {
        std::string nombre_clave = pair.first.as<std::string>();
        std::cout << "\nLoading " << nombre_clave << " entity\n";
        sol::table data = pair.second.as<sol::table>();
        // if is configuration we delegate to our expert function
        if (nombre_clave == "Configuracion") {
            load_lua_configuration(engine, data);
        }
        // if is a normal entity
        else {

            //prefab
            sol::object prefab = data["prefab"];
            if (prefab.valid() && prefab.is<std::string>()) {
                instantiate(engine, prefab.as<std::string>());
            }
            //Components
            else {
                sol::table components_lua = data["components"];

                if (components_lua.valid()) {
                    tasy::entity nueva_entidad = engine->create_entity();

                    // Inyectamos los componentes usando la fabrica
                    lua_component_registry.parse_lua_components(components_lua, nueva_entidad);
                    current_level_entities.push_back(nueva_entidad);
                }
            }
        }
    }
}

void tasy::lua_user::unload_level(tasy::engine* engine)
{
    for (tasy::entity ent : current_level_entities) {
        engine->erase_entity(ent);
    }
    current_level_entities.clear();
}

void tasy::lua_user::load_lua_configuration(tasy::engine* engine, sol::table config_data) {

    // Cargamos el SkyDome (Si existe en el archivo Lua)
    if (config_data["sky_dome"].valid()) {
        sol::table sky_dome = config_data["sky_dome"];
        if (!sky_dome.empty()) {

            // Usamos .get_or() por si a tu amiga se le olvida poner un par�metro, que tenga valores por defecto y no crashee
            std::string textura = sky_dome.get_or("textura", std::string("assets/2D/tiling.png"));
            float curvatura = sky_dome.get_or("curvatura", 30.0f);
            float repeticion = sky_dome.get_or("repeticion", 1.0f);

            engine->set_sky_dome(textura, curvatura, repeticion);
        }

        // FIXME: investigate why `level["Configuration"].sky_plane` is missing in the Lua table.
        auto sky_plane_maybe = config_data.get<std::optional<sol::table>>("sky_plane");
        // sol::table sky_plane = config_data["sky_plane"];
        if (sky_plane_maybe.has_value()) {
            auto sky_plane = sky_plane_maybe.value();
            std::string textura = sky_plane.get_or("textura", std::string("assets/2D/tiling.png"));
            //Entre 0 y 1
            float curvatura = sky_plane.get_or("curvatura", 0.0f);
            float scale = sky_plane.get_or("escala", 1000.0f);
            float distance = sky_plane.get_or("distancia", 4000.0f);
            bool draw_first = sky_plane.get_or("dibujar_primero", true);
            int x_segments = sky_plane.get_or("segmentos_en_x", 1);
            int y_segments = sky_plane.get_or("segmentos_en_y", 1);
            float tiling = sky_plane.get_or("repeticion", 100.0f);

            engine->set_sky_plane(textura, scale, tiling, distance, curvatura, draw_first, x_segments, y_segments);
        }
    }

    // estaria bien para un futuro a�adir aqui gravedad
    // a�adir en Lua 'gravedad = -9.8'
    // if (config_data["gravedad"].valid()) { ... }
}

void tasy::lua_user::destroy() {
    lua_component_registry.destroy();

    lua_state.reset();
}

void tasy::lua_user::instantiate(tasy::engine* engine, const std::string& path)
{
    sol::table prefab = lua_state.value().script_file(path);
    tasy::entity entity = engine->create_entity();

    lua_component_registry.parse_lua_components(prefab, entity);

    current_level_entities.push_back(entity);
}

