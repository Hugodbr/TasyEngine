#ifndef TASY_SPEAKER_CORE
#define TASY_SPEAKER_CORE

#include <cstdint>

namespace tasy {
	using speaker_volume = float;

	struct speaker_core {

		speaker_volume volume = 1;

	};
}

#endif