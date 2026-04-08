#ifndef TASY_SPEAKER_SPATIAL
#define TASY_SPEAKER_SPATIAL

#include <limits>

namespace tasy {
	struct speaker_spatial {
		float min_dist;
		float max_dist;
	};

	inline constexpr speaker_spatial make_speaker_spatial_default() {
		return speaker_spatial{
			.min_dist = std::numeric_limits<float>::signaling_NaN(),
			.max_dist = std::numeric_limits<float>::signaling_NaN()
		};
	}
}

#endif
