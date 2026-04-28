#ifndef TASY_SPEAKER_CORE
#define TASY_SPEAKER_CORE

#include <cstdint>

namespace tasy {
	using speaker_volume = float;

	struct speaker_core {
		speaker_volume volume;
	};
	inline constexpr speaker_core make_speaker_core(const speaker_volume volume) {
		return speaker_core{
			.volume = volume
		};
	};
	inline constexpr speaker_core make_speaker_core_default() {
		return make_speaker_core(1.0f);
	}
}

#endif