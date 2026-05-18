#ifndef TASY_BUNDLE_HPP
#define TASY_BUNDLE_HPP

#include <tasy_speaker.hpp>
#include <tasy_speaker_core.hpp>
#include <tasy_speaker_spatial.hpp>
#include <tasy_event.hpp>
#include <tasy_event_spatial.hpp>

#include <components/tasy_rendering_entity.hpp>

namespace tasy {
    struct speaker_bundle_flat {
        tasy::speaker speaker;
        tasy::speaker_core core;
    };
    struct speaker_bundle_threedimensional {
        tasy::speaker speaker;
        tasy::speaker_core core;
        tasy::speaker_spatial spatial;
    };

    inline constexpr speaker_bundle_flat make_speaker_bundle_flat(
        const std::string_view sound_name, speaker::speaker_flags flags, speaker_volume volume
    ) {
        tasy::debugbreak_fail_if(
            flags & speaker::speaker_flags_three_dimensional,
            "Speaker has three dimensional flag, use make_speaker_bundle_threedimensional instead"
        );
        return speaker_bundle_flat{
            .speaker = make_speaker(sound_name, flags /*& ~speaker::speaker_flags_three_dimensional*/),
            .core = make_speaker_core(volume)
        };
    }
    inline constexpr speaker_bundle_threedimensional make_speaker_bundle_threedimensional(
        const std::string_view sound_name, speaker::speaker_flags flags, speaker_volume volume,
        float min_dist, float max_dist
    ) {
        tasy::debugbreak_fail_unless(
            flags & speaker::speaker_flags_three_dimensional,
            "Speaker does not have three dimensional flag, use make_speaker_bundle_flat instead"
        );
        return speaker_bundle_threedimensional{
            .speaker = make_speaker(sound_name, flags /*| speaker::speaker_flags_three_dimensional*/),
            .core = make_speaker_core(volume),
            .spatial = speaker_spatial{min_dist, max_dist}
        };
    }


    struct event_bundle_flat {
        tasy::event event;
    };
    struct event_bundle_threedimensional {
        tasy::event event;
        tasy::event_spatial spatial;
    };

    inline constexpr event_bundle_flat make_event_bundle_flat(const std::string_view name) {
        return event_bundle_flat{
            .event = make_event(name)
        };
    }
    inline constexpr event_bundle_threedimensional make_event_bundle_threedimensional(
        const std::string_view name, float min_dist, float max_dist
    ) {
        return event_bundle_threedimensional{
            .event = make_event(name),
            .spatial = event_spatial{min_dist, max_dist}
        };
    }
    inline constexpr event_bundle_threedimensional make_event_bundle_threedimensional_default(
        const std::string_view name
    ) {
        return event_bundle_threedimensional{
            .event = make_event(name),
            .spatial = make_event_spatial_default()
        };
    }


    struct rendering_entity_descriptor_aabb {
        tasy::rendering_entity_descriptor descriptor;
    };
    inline constexpr rendering_entity_descriptor_aabb make_rendering_entity_descriptor_aabb(const std::string_view mesh_name) {
        return rendering_entity_descriptor_aabb{
            .descriptor = make_rendering_entity_descriptor(mesh_name)
        };
    }


    struct image_descriptor_rect_bundle {
        tasy::image_descriptor descriptor;
        tasy::rect rect;
    };
    struct image_descriptor_rect_panel_bundle {
        tasy::image_descriptor descriptor;
        tasy::rect rect;
        tasy::panel_auto panel;
    };

    inline constexpr image_descriptor_rect_bundle make_image_descriptor_rect_bundle_visible(
        const std::string_view image_path, const tasy::rect &rect
    ) {
        return image_descriptor_rect_bundle{
            .descriptor = make_image_descriptor_visible(image_path),
            .rect = rect
        };
    }
    inline constexpr image_descriptor_rect_bundle make_image_descriptor_rect_bundle_invisible(
        const std::string_view image_path, const tasy::rect &rect
    ) {
        return image_descriptor_rect_bundle{
            .descriptor = make_image_descriptor_invisible(image_path),
            .rect = rect
        };
    }
    inline constexpr image_descriptor_rect_panel_bundle make_image_descriptor_rect_panel_bundle_visible(
        const std::string_view image_path, const tasy::rect &rect, const tasy::panel_auto &panel
    ) {
        return image_descriptor_rect_panel_bundle{
            .descriptor = make_image_descriptor_visible(image_path),
            .rect = rect,
            .panel = panel
        };
    }
    inline constexpr image_descriptor_rect_panel_bundle make_image_descriptor_rect_panel_bundle_invisible(
        const std::string_view image_path, const tasy::rect &rect, const tasy::panel_auto &panel
    ) {
        return image_descriptor_rect_panel_bundle{
            .descriptor = make_image_descriptor_invisible(image_path),
            .rect = rect,
            .panel = panel
        };
    }


    struct uitext_descriptor_rect_bundle {
        tasy::uitext_descriptor descriptor;
        tasy::rect rect;
    };
    struct uitext_descriptor_rect_panel_bundle {
        tasy::uitext_descriptor descriptor;
        tasy::rect rect;
        tasy::panel_auto panel;
    };
    inline constexpr uitext_descriptor_rect_bundle make_uitext_descriptor_rect_bundle(
        const tasy::uitext_descriptor &descriptor, const tasy::rect &rect
    ) {
        return uitext_descriptor_rect_bundle{
            .descriptor = descriptor,
            .rect = rect
        };
    }
    inline constexpr uitext_descriptor_rect_panel_bundle make_uitext_descriptor_rect_panel_bundle(
        const tasy::uitext_descriptor &descriptor, const tasy::rect &rect, const tasy::panel_auto &panel
    ) {
        return uitext_descriptor_rect_panel_bundle{
            .descriptor = descriptor,
            .rect = rect,
            .panel = panel
        };
    }
}
#endif
