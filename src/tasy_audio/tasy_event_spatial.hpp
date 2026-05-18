#ifndef TASY_EVENT_SPATIAL
#define TASY_EVENT_SPATIAL

#include <cmath>
#include <limits>

namespace tasy {
	struct event_spatial {
		float min_dist;
		float max_dist;
	};

	inline constexpr event_spatial make_event_spatial_default() {
		return event_spatial{
			.min_dist = std::numeric_limits<float>::quiet_NaN(),
			.max_dist = std::numeric_limits<float>::quiet_NaN()
		};
	}

	inline constexpr event_spatial make_event_spatial(float min_dist, float max_dist) {
		return event_spatial{
			.min_dist = min_dist,
			.max_dist = max_dist
		};
	}
}

#endif
