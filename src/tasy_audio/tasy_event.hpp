#ifndef TASY_EVENT
#define TASY_EVENT

#include <array>
#include <cstddef>

namespace tasy {
	struct event {
		inline static constexpr std::size_t event_name_capacity{31};
		tasy::inplace_string<event_name_capacity> event_name;	//Name of the event
		void* instance; // ???????? @Paulalemany @ChichoRD no gusta
	};

	struct event_descriptor {
		tasy::inplace_string<event::event_name_capacity> event_name;	//Name of the event
	};

	inline constexpr event make_event_default() {
		return event{
			.event_name{},
			.instance = nullptr
		};
	}

	inline constexpr event make_event(const std::string_view name) {
		return event{
			.event_name{name},
			.instance = nullptr
		};
	}
}

#endif