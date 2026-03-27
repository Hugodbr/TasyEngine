#ifndef TASY_SPEAKER
#define TASY_SPEAKER

#include <cstdint>
#include <limits>
#include <array>

namespace tasy {	
	enum speaker_flags : std::uint8_t {
		speaker_flags_none = 0,
		speaker_flags_mute = 1 << 0,
		speaker_flags_loop = 1 << 1,
		speaker_flags_three_dimensional = 1 << 2
	};
	using speaker_volume = float;
	struct speaker_spatial {
		// NOTE: poison value
		// SEE: [`tasy_audio.hpp`](./tasy_audio.hpp:49)
		float min_dist{std::numeric_limits<float>::signaling_NaN()};
		float max_dist{std::numeric_limits<float>::signaling_NaN()};
	};
	
	// TODO: investigate if you can work with spliting the speaker component into each individual parts
	// Right now it is a bit big in size.
	// Think if in every operation you use a `speaker`, you actually utilise all fields.
	// This can help you identify which fields are used together often and which fields are not.
	// And so you can group the commonly used together in the same structs but keep separate the rarely used
	struct speaker {
		inline static constexpr std::size_t sound_name_capacity{32};

		speaker_spatial spatial_settings;
		speaker_volume volume;
		speaker_flags flags;

		// TODO: should also keep track of the actual sound_name occupied SIZE
		// then you may construct strings or string_views when neeeded with `std::string[_view]{sound_name.data(), sound_name_size}` 
		std::array<char, sound_name_capacity> sound_name;
	};
}

#endif
