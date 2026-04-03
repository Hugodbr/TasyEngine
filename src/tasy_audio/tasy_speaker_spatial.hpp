#ifndef TASY_SPEAKER_SPATIAL
#define TASY_SPEAKER_SPATIAL

#include <limits>

namespace tasy {
	struct speaker_spatial {

		float min_dist{ std::numeric_limits<float>::signaling_NaN() };
		float max_dist{ std::numeric_limits<float>::signaling_NaN() };
	};
}

#endif
