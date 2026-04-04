#ifndef TASY_EVENT
#define TASY_EVENT

#include <array>
#include <cstddef>

namespace tasy {
	struct event {

		inline static constexpr std::size_t event_name_capacity{32};
		std::array<char, event_name_capacity> event_name{};	//Name of the event

		void* instance{};

		event(const char* name) {
			
			std::snprintf(event_name.data(), event_name.size(), "%s", name);
		}
	};
}

#endif