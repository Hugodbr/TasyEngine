#ifndef TASY_SPEAKER
#define TASY_SPEAKER

#include <cstdint>
#include <limits>
#include <array>
#include <string_view>
#include <tasy_inplace_string.hpp>

namespace tasy {	
	struct speaker {
 
		enum speaker_flags : std::uint8_t {
			speaker_flags_none = 0,
			speaker_flags_mute = 1 << 0,
			speaker_flags_loop = 1 << 1,
			speaker_flags_three_dimensional = 1 << 2
		};

		inline static constexpr std::size_t sound_name_capacity{31};
		tasy::inplace_string<sound_name_capacity> sound_name;
		speaker_flags flags;
	};

	inline constexpr speaker make_speaker_default() {
		return speaker{
			.sound_name{},
			.flags = speaker::speaker_flags_none
		};
	}
	inline constexpr speaker make_speaker(const std::string_view sound_name, const speaker::speaker_flags flags) {
		return speaker{
			.sound_name{sound_name},
			.flags = flags
		};
	}
}

#endif
