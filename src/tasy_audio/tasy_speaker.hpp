#ifndef TASY_SPEAKER
#define TASY_SPEAKER

#include <cstdint>
#include <limits>
#include <array>

namespace tasy {	
	struct speaker {
 
		enum speaker_flags : std::uint8_t {
			speaker_flags_none = 0,
			speaker_flags_mute = 1 << 0,
			speaker_flags_loop = 1 << 1,
			speaker_flags_three_dimensional = 1 << 2
		};

		inline static constexpr std::size_t sound_name_capacity{32};
		std::array<char, sound_name_capacity> sound_name{};
		speaker_flags flags = speaker_flags_none;

		std::uint8_t sound_name_size{ 0 };
		speaker() = default;


		speaker(const char* name) {
			sound_name_size = (std::uint8_t)std::min(std::strlen(name), sound_name_capacity);
			std::memcpy(sound_name.data(), name, sound_name_size);
		}
	};
}

#endif
