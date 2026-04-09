#ifndef TASY_EVENT
#define TASY_EVENT

#include <array>
#include <cstddef>

namespace tasy {
	struct event {
		inline static constexpr std::size_t event_name_capacity{32};
		tasy::inplace_string<event_name_capacity> event_name;	//Name of the event
		void* instance; // ???????? @Paulalemany @ChichoRD no gusta
	};

	inline constexpr event make_event_default() {
		return event{
			.event_name{},
			.instance = nullptr
		};
	}
}

#endif