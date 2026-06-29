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
#include <2d_rendering/components/tasy_panel.hpp>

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

#include <tasy_engine.hpp>
#include <functional>
#include "tasy_bundle.hpp"


// EXTENSION AND FILE CHECKER----------------------------------------------
#include <filesystem>
#include <string_view>
#include <initializer_list>
#include <algorithm>

namespace fs = std::filesystem;

bool fileExistsWithExtension(
    const fs::path& path,
    std::initializer_list<std::string_view> extensions)
{
    if (!fs::exists(path) || !fs::is_regular_file(path))
        return false;

    const auto ext = path.extension().string();

    return std::find(extensions.begin(), extensions.end(), ext) != extensions.end();
}
bool fileExistsWithExtension(
    const fs::path& path,
    std::string_view extensions)
{
	return fileExistsWithExtension(path, { extensions });
}
//--------------------------------------------------------------------------

template<class T>
using bool_fn = std::function<bool(tasy::entity, T&&)>;

namespace tasy {
    static void register_engine_types_vector(tasy::lua_user &binder) {
       binder.register_usertype<tasy::vec2_f32>("Vec2",
            // sol::constructors<vec2_f32(float, float)>(),
           // 1. FACTORY: teach how to build a Vec3 from Lua
           // sol::call_constructor,
           "MakeVec2Zero", sol::factories(make_vec2_f32_zero),
           "MakeVec2", sol::factories(make_vec2_f32),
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
            //   sol::constructors<vec3_f32(float, float, float)>(),
           // 1. FACTORY: teach how to build a Vec3 from Lua
           // sol::call_constructor,
           "MakeVec3Zero", sol::factories(make_vec3_f32_zero),
           "MakeVec3", sol::factories(make_vec3_f32),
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
                // sol::constructors<vec4_f32(float, float, float, float)>(),
           // 1. FACTORY: teach how to build a Vec4 from Lua
           // sol::call_constructor,
              "MakeVec4Zero", sol::factories(make_vec4_f32_zero),
                "MakeVec4", sol::factories(make_vec4_f32),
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
            //   sol::constructors<quaternion_f32(float, float, float, float)>(),
           // 1. FACTORY: teach how to build a Quaternion from Lua
           // sol::call_constructor,
           "MakeQuaternionIdentity", sol::factories(make_quaternion_f32_identity),
           "MakeQuaternion", sol::factories(make_quaternion_f32),
           "FromAxisAngle", sol::factories(quaternion_f32_from_axis_angle),
           "LookZUpLH", sol::factories(quaternion_f32_look_z_up_lh),
           "LookZUpRH", sol::factories(quaternion_f32_look_z_up_rh),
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

    void register_engine_descriptors(tasy::engine &engine, tasy::lua_user &binder) {
        tasy::register_scripting_type<speaker_bundle_flat>(binder, "SpeakerBundleFlat", "speaker_bundle_flat",
            [&engine](tasy::entity entity, speaker_bundle_flat &&component) {
                engine.add_component_bundle_speaker_flat(
                    entity,
                    component.speaker,
                    component.core
                );
            },
            "MakeSpeakerBundleFlat", sol::factories(make_speaker_bundle_flat)
        );
        tasy::register_scripting_type<speaker_bundle_threedimensional>(binder, "SpeakerBundleThreeDimensional", "speaker_bundle_threedimensional",
            [&engine](tasy::entity entity, speaker_bundle_threedimensional &&component) {
                engine.add_component_bundle_speaker_threedimensional(
                    entity,
                    component.speaker,
                    component.core,
                    component.spatial
                );
            },
            "MakeSpeakerBundleThreeDimensional", sol::factories(make_speaker_bundle_threedimensional)
        );

        tasy::register_scripting_type<event_bundle_flat>(binder, "EventBundleFlat", "event_bundle_flat",
            [&engine](tasy::entity entity, event_bundle_flat &&component) {
                engine.add_component_bundle_event_flat(entity, component.event);
            },
            "MakeEventBundleFlat", sol::factories(make_event_bundle_flat)
        );
        tasy::register_scripting_type<event_bundle_threedimensional>(binder, "EventBundleThreeDimensional", "event_bundle_threedimensional",
            [&engine](tasy::entity entity, event_bundle_threedimensional &&component) {
                engine.add_component_bundle_event_threedimensional(
                    entity,
                    component.event,
                    component.spatial
                );
            },
            "MakeEventBundleThreeDimensional", sol::factories(make_event_bundle_threedimensional),
            "MakeEventBundleThreeDimensionalDefault", sol::factories(make_event_bundle_threedimensional_default)
        );

        tasy::register_scripting_type<rendering_entity_descriptor>(binder, "RenderingEntityDescriptor", "rendering_entity_descriptor",
            bool_fn<rendering_entity_descriptor&&>{
                [&engine](tasy::entity entity, rendering_entity_descriptor&& component) -> bool {
                    if (!fileExistsWithExtension(make_string(component.mesh_name), ".mesh")) {
                        std::cout << "Mesh file does not exist: " << make_string(component.mesh_name) << '\n';
                        std::cout << "Please ensure the mesh file is present in the correct directory, or that the name is correct.\n";
                        return false;
                    }
                    auto node = engine.find_component_ok<tasy::node>(entity);
                    if (node.has_value()) {
                        engine.add_component_rendering_entity(entity, std::forward<rendering_entity_descriptor>(component), node.value().get());
                    }
                    else {
                        engine.add_component_bundle_rendering_entity(entity, std::forward<rendering_entity_descriptor>(component));
                    }
                    return true;
                } 
            },
            "MakeRenderingEntityDescriptor", sol::factories(make_rendering_entity_descriptor),
            "mesh_name", &rendering_entity_descriptor::mesh_name
        );
        tasy::register_scripting_type<rendering_entity_descriptor_aabb>(binder, "RenderingEntityDescriptorAABB", "rendering_entity_descriptor_aabb",
            bool_fn<rendering_entity_descriptor_aabb&&>{
                [&engine](tasy::entity entity, rendering_entity_descriptor_aabb&& component) -> bool {
                    if (!fileExistsWithExtension(make_string(component.descriptor.mesh_name), ".mesh")) {
                        std::cout << "Mesh file does not exist: " << make_string(component.descriptor.mesh_name) << '\n';
						std::cout << "Please ensure the mesh file is present in the correct directory, or that the name is correct.\n";
                        return false;
                    }
                    auto node = engine.find_component_ok<tasy::node>(entity);
                    if (node.has_value()) {
                        engine.add_component_rendering_entity_aabb(entity, std::forward<rendering_entity_descriptor>(component.descriptor), node.value().get());
                        //engine.add_component_rendering_entity(entity, component.descriptor, node.value().get());
                    }
                    else {
                        engine.add_component_bundle_rendering_entity_aabb(entity, std::forward<rendering_entity_descriptor>(component.descriptor));
                    }
                    return true;
                }
            },
            "MakeRenderingEntityDescriptorAABB", sol::factories(make_rendering_entity_descriptor_aabb),
            "descriptor", &rendering_entity_descriptor_aabb::descriptor
        );


        tasy::register_scripting_type<world_image_descriptor>(binder, "WorldImageDescriptor", "world_image_descriptor",
            [&engine](tasy::entity entity, world_image_descriptor &&component) {
                /*if (!fileExistsWithExtension(make_string(component.image_name), {".png",".jpg",".jpeg"})) {
                    return false;
                }*/
                auto node = engine.find_component_ok<tasy::node>(entity);
                if (node.has_value()) {
                    engine.add_component_world_image(entity, std::forward<world_image_descriptor>(component), node.value().get());
                } else {
                    engine.add_component_bundle_world_image(entity, std::forward<world_image_descriptor>(component));
                }
                //return true;
            },
            "MakeWorldImageDescriptor", sol::factories(make_world_image_descriptor),
            "image_name", &world_image_descriptor::image_name
        );
        tasy::register_scripting_type<camera_descriptor>(binder, "CameraDescriptor", "camera_descriptor",
            [&engine](tasy::entity entity, camera_descriptor &&component) {
                auto node = engine.find_component_ok<tasy::node>(entity);
                if (node.has_value()) {
                    engine.add_component_camera(entity, std::forward<camera_descriptor>(component), node.value().get());
                } else {
                    engine.add_component_bundle_camera(entity, std::forward<camera_descriptor>(component));
                }
            },
            sol::constructors<camera_descriptor(float, float, float)>(),
            "fov", &camera_descriptor::fov,
            "near_plane_distance", &camera_descriptor::near_plane_distance,
            "far_plane_distance", &camera_descriptor::far_plane_distance
        );
        tasy::register_scripting_type<light_descriptor>(binder, "LightDescriptor", "light_descriptor",
            [&engine](tasy::entity entity, light_descriptor &&component) {
                auto node = engine.find_component_ok<tasy::node>(entity);
                if (node.has_value()) {
                    engine.add_component_light(entity, std::forward<light_descriptor>(component), node.value().get());
                } else {
                    engine.add_component_bundle_light(entity, std::forward<light_descriptor>(component));
                }
            },
            sol::constructors<light_descriptor(vec3_f32, float, light::types)>(),
            "color", &light_descriptor::color,
            "range", &light_descriptor::range,
            "light_type", &light_descriptor::light_type
        );
        tasy::register_scripting_type<particle_generator_descriptor>(binder, "ParticleGeneratorDescriptor", "particle_generator_descriptor",
            [&engine](tasy::entity entity, particle_generator_descriptor &&component) {
                auto node = engine.find_component_ok<tasy::node>(entity);
                if (node.has_value()) {
                    engine.add_component_particle_generator(entity, std::forward<particle_generator_descriptor>(component), node.value().get());
                } else {
                    engine.add_component_bundle_particle_generator(entity, std::forward<particle_generator_descriptor>(component));
                }
            },
            // sol::constructors<particle_generator_descriptor()>(),
            "MakeParticleGeneratorDescriptorDefault", sol::factories(make_particle_generator_descriptor_default),
            "type_emitter", &particle_generator_descriptor::type_emitter,
            "type_particle", &particle_generator_descriptor::type_particle,
            // static_assert(false, "// TODO"),
            "active", &particle_generator_descriptor::active,
            "quota", &particle_generator_descriptor::quota,
            "particle_size", &particle_generator_descriptor::particle_size,
            "emission_direction", &particle_generator_descriptor::emision_direction,
            "particles_initial_velocity", &particle_generator_descriptor::particles_initial_velocity,
            "angle", &particle_generator_descriptor::angle,
            "particles_per_second", &particle_generator_descriptor::particles_per_second,
            "time_to_live", &particle_generator_descriptor::time_to_live,
            "start_spectrum_initial_color", &particle_generator_descriptor::start_spectrum_initial_color,
            "end_spectrum_initial_color", &particle_generator_descriptor::end_spectrum_initial_color,
            "force_for_particles_per_second", &particle_generator_descriptor::force_for_particles_per_second,
            "colour_change_per_second", &particle_generator_descriptor::colour_change_per_second,
            "particle_min_initial_size", &particle_generator_descriptor::particle_min_initial_size,
            "particle_max_initial_size", &particle_generator_descriptor::particle_max_initial_size,
            "particle_scale_per_second", &particle_generator_descriptor::particle_scale_per_second,
            "particle_min_rotation_speed", &particle_generator_descriptor::particle_min_rotation_speed,
            "particle_max_rotation_speed", &particle_generator_descriptor::particle_max_rotation_speed,
            "particle_generates_with_random_rotation", &particle_generator_descriptor::particle_generates_with_random_rotation
        );
        
        // XXX: not needed because all components that depend on node auto-add it
        // tasy::register_scripting_type<node>(ecs);


        tasy::register_scripting_type<panel_auto>(binder, "PanelAuto", "panel_auto",
            [&engine](tasy::entity entity, panel_auto &&component) {
                if (!engine.find_component_ok<tasy::panel_identifier>(entity)) {
                    auto my_panel = engine.add_new_panel(component.visible);
                    engine.emplace_component<panel_identifier>(entity, my_panel);
                }
            },
            sol::constructors<panel_auto(bool)>(),
            "visible", &panel_auto::visible
        );

        tasy::register_scripting_type<image_descriptor_rect_bundle>(binder, "ImageDescriptorRectBundle", "image_descriptor_rect_bundle",
            [&engine](tasy::entity entity, image_descriptor_rect_bundle &&component) {
                auto stored_panel = engine.find_component<panel_identifier>(entity);
                auto stored_rect = engine.find_component_ok<rect>(entity);
                if (stored_rect.has_value()) {
                    if (component.descriptor.visible) {
                        engine.add_component_image_visible(entity, stored_panel.id, component.descriptor, stored_rect.value().get());
                    } else {
                        engine.add_component_image_invisible(entity, stored_panel.id, component.descriptor, stored_rect.value().get());
                    }
                } else {
                    if (component.descriptor.visible) {
                        engine.add_component_bundle_image_visible(entity, stored_panel.id, component.descriptor, std::move(component.rect));
                    } else {
                        engine.add_component_bundle_image_invisible(entity, stored_panel.id, component.descriptor, std::move(component.rect));
                    }
                }
            },
            "MakeImageDescriptorRectBundleVisible", sol::factories(make_image_descriptor_rect_bundle_visible),
            "MakeImageDescriptorRectBundleInvisible", sol::factories(make_image_descriptor_rect_bundle_invisible),
            "descriptor", &image_descriptor_rect_bundle::descriptor,
            "rect", &image_descriptor_rect_bundle::rect
        );
        tasy::register_scripting_type<image_descriptor_rect_panel_bundle>(binder, "ImageDescriptorRectPanelBundle", "image_descriptor_rect_panel_bundle",
            [&engine](tasy::entity entity, image_descriptor_rect_panel_bundle &&component) {
                auto stored_panel = engine.find_component_ok<panel_identifier>(entity);
                auto stored_rect = engine.find_component_ok<rect>(entity);
                if (stored_panel.has_value()) {
                    if (stored_rect.has_value()) {
                        if (component.descriptor.visible) {
                            engine.add_component_image_visible(entity, stored_panel.value().get().id, component.descriptor, stored_rect.value().get());
                        } else {
                            engine.add_component_image_invisible(entity, stored_panel.value().get().id, component.descriptor, stored_rect.value().get());
                        }
                    } else {
                        if (component.descriptor.visible) {
                            engine.add_component_bundle_image_visible(entity, stored_panel.value().get().id, component.descriptor, std::move(component.rect));
                        } else {
                            engine.add_component_bundle_image_invisible(entity, stored_panel.value().get().id, component.descriptor, std::move(component.rect));
                        }
                    }
                } else {
                    auto my_panel = engine.add_new_panel(component.panel.visible);
                    if (stored_rect.has_value()) {
                        if (component.descriptor.visible) {
                            engine.add_component_image_visible(entity, my_panel, component.descriptor, stored_rect.value().get());
                        } else {
                            engine.add_component_image_invisible(entity, my_panel, component.descriptor, stored_rect.value().get());
                        }
                    } else {
                        if (component.descriptor.visible) {
                            engine.add_component_bundle_image_visible(entity, my_panel, component.descriptor, std::move(component.rect));
                        } else {
                            engine.add_component_bundle_image_invisible(entity, my_panel, component.descriptor, std::move(component.rect));
                        }
                    }
                    engine.emplace_component<panel_identifier>(entity, my_panel);
                }
            },
            "MakeImageDescriptorRectPanelBundleVisible", sol::factories(make_image_descriptor_rect_panel_bundle_visible),
            "MakeImageDescriptorRectPanelBundleInvisible", sol::factories(make_image_descriptor_rect_panel_bundle_invisible),
            "descriptor", &image_descriptor_rect_panel_bundle::descriptor,
            "rect", &image_descriptor_rect_panel_bundle::rect,
            "panel", &image_descriptor_rect_panel_bundle::panel
        );
        
        tasy::register_scripting_type<uitext_descriptor>(binder, "UITextDescriptor", "uitext_descriptor",
            [&engine](tasy::entity entity, uitext_descriptor &&component) {
                (void)engine; (void)entity; (void)component;
                tasy::debugbreak_fail_message(
                    "error: cannot add a uitext_descriptor directly to an entity, it must be added through a bundle that also adds a rect and optionally a panel"
                );
            },
            "MakeUITextDescriptor", sol::factories(make_uitext_descriptor),
            "color", &uitext_descriptor::color,
            "font_size", &uitext_descriptor::font_size,
            "text", &uitext_descriptor::text,
            "font_path", &uitext_descriptor::font_path,
            "visible", &uitext_descriptor::visible
        );
        tasy::register_scripting_type<uitext_descriptor_rect_bundle>(binder, "UITextDescriptorRectBundle", "uitext_descriptor_rect_bundle",
            [&engine](tasy::entity entity, uitext_descriptor_rect_bundle &&component) {
                auto stored_panel = engine.find_component<panel_identifier>(entity);
                auto stored_rect = engine.find_component_ok<rect>(entity);
                if (stored_rect.has_value()) {
                    engine.add_component_text(entity, stored_panel.id, component.descriptor, stored_rect.value().get());
                } else {
                    engine.add_component_bundle_text(entity, stored_panel.id, component.descriptor, std::move(component.rect));
                }
            },
            "MakeUITextDescriptorRectBundle", sol::factories(make_uitext_descriptor_rect_bundle),
            "descriptor", &uitext_descriptor_rect_bundle::descriptor,
            "rect", &uitext_descriptor_rect_bundle::rect
        );
        tasy::register_scripting_type<uitext_descriptor_rect_panel_bundle>(binder, "UITextDescriptorRectPanelBundle", "uitext_descriptor_rect_panel_bundle",
            [&engine](tasy::entity entity, uitext_descriptor_rect_panel_bundle &&component) {
                auto stored_panel = engine.find_component_ok<panel_identifier>(entity);
                auto stored_rect = engine.find_component_ok<rect>(entity);
                if (stored_panel.has_value()) {
                    if (stored_rect.has_value()) {
                        engine.add_component_text(entity, stored_panel.value().get().id, component.descriptor, stored_rect.value().get());
                    } else {
                        engine.add_component_bundle_text(entity, stored_panel.value().get().id, component.descriptor, std::move(component.rect));
                    }
                } else {
                    auto my_panel = engine.add_new_panel(component.panel.visible);
                    if (stored_rect.has_value()) {
                        engine.add_component_text(entity, my_panel, component.descriptor, stored_rect.value().get());
                    } else {
                        engine.add_component_bundle_text(entity, my_panel, component.descriptor, std::move(component.rect));
                    }
                    engine.emplace_component<panel_identifier>(entity, my_panel);
                }
            },
            "MakeUITextDescriptorRectPanelBundle", sol::factories(make_uitext_descriptor_rect_panel_bundle),
            "descriptor", &uitext_descriptor_rect_panel_bundle::descriptor,
            "rect", &uitext_descriptor_rect_panel_bundle::rect,
            "panel", &uitext_descriptor_rect_panel_bundle::panel
        );
    }

    void register_engine_components(tasy::engine &engine, tasy::ecs &ecs, tasy::lua_user &binder) {
        tasy::register_component_with_scripting<position>(ecs, binder, "Position", "position",
            std::bind_front(&tasy::engine::set_component<position>, &engine),
            sol::constructors<position(vec3_f32)>(),
            "value", &position::pos
        );
        tasy::register_component_with_scripting<orientation>(ecs, binder, "Orientation", "orientation",
            std::bind_front(&tasy::engine::set_component<orientation>, &engine),
            sol::constructors<orientation(quaternion_f32)>(),
            "value", &orientation::ori
        );
        tasy::register_component_with_scripting<scale>(ecs, binder, "Scale", "scale",
            std::bind_front(&tasy::engine::set_component<scale>, &engine),
            sol::constructors<scale(vec3_f32)>(),
            "value", &scale::scale
        );

        tasy::register_component<rendering_entity>(ecs);
        tasy::register_component_with_scripting<aabb>(ecs, binder, "AABB", "aabb",
            std::bind_front(&tasy::engine::set_component<aabb>, &engine),
            sol::constructors<aabb(vec3_f32)>(),
            "box", &aabb::box
        );

        tasy::register_component<world_image>(ecs);
        tasy::register_component<camera>(ecs);
        tasy::register_component<light>(ecs);
        tasy::register_component<particle_generator>(ecs);
        tasy::register_component<node>(ecs);
        tasy::register_component_with_scripting<panel_identifier>(ecs, binder, "PanelIdentifier", "panel_identifier",
            std::bind_front(&tasy::engine::set_component<panel_identifier>, &engine),
            // sol::constructors<panel_identifier(tasy::panel)>(),
            "MakePanelIdentifier", sol::factories(make_panel_identifier),
            "id", &panel_identifier::id
        );
       
        tasy::register_component_with_scripting<button>(ecs, binder, "Button", "button",
            std::bind_front(&tasy::engine::emplace_component<button, button>, &engine),
            "MakeButton", sol::factories(make_button_idle),
            "state", &button::state,
            "idle_texture", &button::idle_texture,
            "hover_texture", &button::hover_texture,
            "pressed_texture", &button::pressed_texture
        );

// #pragma message("[tasy_binding.cpp] warning: missing scripting for image2d and uitext components")
        tasy::register_component<image2d>(ecs);
        tasy::register_component<uitext>(ecs);


        tasy::register_component_with_scripting<rect>(ecs, binder, "Rect", "rect",
            std::bind_front(&tasy::engine::set_component<rect>, &engine),
            "MakeRectCentered", sol::factories(make_rect_centered),
            "MakeRectCorner", sol::factories(make_rect_corner),
            "position", &rect::position,
            "scale", &rect::scale,
            "center", &rect::center
        );

        tasy::register_component<speaker>(ecs);
        tasy::register_component<speaker_core>(ecs);
        tasy::register_component_with_scripting<speaker_spatial>(ecs, binder, "SpeakerSpatial", "speaker_spatial",
            std::bind_front(&tasy::engine::emplace_component<speaker_spatial, speaker_spatial>, &engine),
            sol::constructors<speaker_spatial(float, float)>()
        );
        tasy::register_component_with_scripting<bank>(ecs, binder, "Bank", "bank",
            std::bind_front(&tasy::engine::set_component<bank>, &engine),
            // sol::no_constructor,
            "MakeBank", sol::factories(make_bank),
            "flag", &bank::bank_flag,
            "name", &bank::bank_name
        );

        tasy::register_component_with_scripting<event>(ecs, binder, "Event", "event",
            std::bind_front(&tasy::engine::set_component<event>, &engine),
            "MakeEvent", sol::factories(make_event),
            "name", &event::event_name
        );

        tasy::register_component_with_scripting<event_spatial>(ecs, binder, "EventSpatial", "event_spatial",
            std::bind_front(&tasy::engine::emplace_component<event_spatial, event_spatial>, &engine),
            sol::constructors<event_spatial(float, float)>(),
            "min_dist", &event_spatial::min_dist,
            "max_dist", &event_spatial::max_dist
        );

        tasy::register_component_with_scripting<listener>(ecs, binder, "Listener", "listener",
            std::bind_front(&tasy::engine::set_component<listener>, &engine)
        );

        tasy::register_component_with_scripting<velocity>(ecs, binder, "Velocity", "velocity",
            std::bind_front(&tasy::engine::set_component<velocity>, &engine),
            sol::constructors<velocity(vec3_f32, vec3_f32, vec3_f32)>(),
            "linear", &velocity::linear,
            "angular_body", &velocity::angular_body,
            "angular_world", &velocity::angular_world
        );
        tasy::register_component_with_scripting<acceleration>(ecs, binder, "Acceleration", "acceleration",
            std::bind_front(&tasy::engine::set_component<acceleration>, &engine),
            sol::constructors<acceleration(vec3_f32, vec3_f32, vec3_f32)>(),
            "linear", &acceleration::linear,
            "angular_body", &acceleration::angular_body,
            "angular_world", &acceleration::angular_world
        );

        tasy::register_component_with_scripting<rigidbody_static>(ecs, binder, "RigidbodyStatic", "rigidbody_static",
            std::bind_front(&tasy::engine::set_component<rigidbody_static>, &engine)
        );
        tasy::register_component_with_scripting<rigidbody_dynamic>(ecs, binder, "RigidbodyDynamic", "rigidbody_dynamic",
            std::bind_front(&tasy::engine::set_component<rigidbody_dynamic>, &engine),
            sol::constructors<rigidbody_dynamic(float, float, float, float, float)>(),
            "MakeRigidbodyDynamicDefault", sol::factories(make_rigidbody_dynamic_default),
            "mass", &rigidbody_dynamic::mass,
            "linear_damping_coef", &rigidbody_dynamic::linear_damping_coef,
            "angular_damping_coef", &rigidbody_dynamic::angular_damping_coef,
            "max_linear_velocity", &rigidbody_dynamic::max_linear_velocity,
            "max_angular_velocity", &rigidbody_dynamic::max_angular_velocity
        );
        tasy::register_component_with_scripting<rigidbody_kinematic>(ecs, binder, "RigidbodyKinematic", "rigidbody_kinematic",
            std::bind_front(&tasy::engine::set_component<rigidbody_kinematic>, &engine),
            sol::constructors<rigidbody_kinematic(float, float, float, float)>(),
            "MakeRigidbodyKinematicDefault", sol::factories(make_rigidbody_kinematic_default),
            "linear_damping_coef", &rigidbody_kinematic::linear_damping_coef,
            "angular_damping_coef", &rigidbody_kinematic::angular_damping_coef,
            "max_linear_velocity", &rigidbody_kinematic::max_linear_velocity,
            "max_angular_velocity", &rigidbody_kinematic::max_angular_velocity
        );

        tasy::register_component_with_scripting<physics_material>(ecs, binder, "PhysicsMaterial", "physics_material",
            std::bind_front(&tasy::engine::set_component<physics_material>, &engine),
            sol::constructors<physics_material(float, float, float)>(),
            "static_friction", &physics_material::static_friction,
            "dynamic_friction", &physics_material::dynamic_friction,
            "restitution", &physics_material::restitution
        );

        tasy::register_component_with_scripting<collider_autofit>(ecs, binder, "ColliderAutofit", "collider_autofit",
            std::bind_front(&tasy::engine::set_component<collider_autofit>, &engine)
        );
        tasy::register_component_with_scripting<collider_box>(ecs, binder, "ColliderBox", "collider_box",
            std::bind_front(&tasy::engine::set_component<collider_box>, &engine),
            sol::constructors<collider_box(vec3_f32)>(),
            "half_extends", &collider_box::half_extends
        );
        tasy::register_component_with_scripting<collider_sphere>(ecs, binder, "ColliderSphere", "collider_sphere",
            std::bind_front(&tasy::engine::set_component<collider_sphere>, &engine),
            sol::constructors<collider_sphere(float)>(),
            "radius", &collider_sphere::radius
        );
        tasy::register_component_with_scripting<collider_capsule>(ecs, binder, "ColliderCapsule", "collider_capsule",
            std::bind_front(&tasy::engine::set_component<collider_capsule>, &engine),
            sol::constructors<collider_capsule(float, float)>(),
            "radius", &collider_capsule::radius,
            "half_height", &collider_capsule::half_height
        );

        tasy::register_component_with_scripting<sensor_fit_with_offset>(ecs, binder, "SensorFitWithOffset", "sensor_fit_with_offset",
            std::bind_front(&tasy::engine::set_component<sensor_fit_with_offset>, &engine),
            sol::constructors<sensor_fit_with_offset(float)>(),
            "offset", &sensor_fit_with_offset::offset
        );
        tasy::register_component_with_scripting<sensor_box>(ecs, binder, "SensorBox", "sensor_box",
            std::bind_front(&tasy::engine::set_component<sensor_box>, &engine),
            sol::constructors<sensor_box(vec3_f32)>(),
            "half_extends", &sensor_box::half_extends
        );
        tasy::register_component_with_scripting<sensor_sphere>(ecs, binder, "SensorSphere", "sensor_sphere",
            std::bind_front(&tasy::engine::set_component<sensor_sphere>, &engine),
            sol::constructors<sensor_sphere(float)>(),
            "radius", &sensor_sphere::radius
        );
        tasy::register_component_with_scripting<sensor_capsule>(ecs, binder, "SensorCapsule", "sensor_capsule",
            std::bind_front(&tasy::engine::set_component<sensor_capsule>, &engine),
            sol::constructors<sensor_capsule(float, float)>(),
            "radius", &sensor_capsule::radius,
            "half_height", &sensor_capsule::half_height
        );
        tasy::register_component<collision>(ecs);
    }
}