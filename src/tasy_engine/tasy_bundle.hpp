#ifndef TASY_BUNDLE_HPP
#define TASY_BUNDLE_HPP

#include <tasy_speaker.hpp>
#include <tasy_speaker_core.hpp>
#include <tasy_speaker_spatial.hpp>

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


    struct rendering_entity_descriptor_aabb {
        tasy::rendering_entity_descriptor descriptor;
    };
    inline constexpr rendering_entity_descriptor_aabb make_rendering_entity_descriptor_aabb(const std::string_view mesh_name) {
        return rendering_entity_descriptor_aabb{
            .descriptor = make_rendering_entity_descriptor(mesh_name)
        };
    }
}

#endif
