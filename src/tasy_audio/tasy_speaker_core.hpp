#ifndef TASY_SPEAKER_CORE
#define TASY_SPEAKER_CORE

#include <cstdint>

namespace tasy {
	using speaker_volume = float;

	struct speaker_core {
		speaker_volume volume;
	};
	inline constexpr speaker_core make_speaker_core_default() {
		return speaker_core{
			.volume = 1.0f
		};
	}
}

#endif