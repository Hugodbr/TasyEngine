#pragma once
#include <chrono>

namespace tasy {
	struct chrono {
		//***C++11 Style:***
		std::chrono::steady_clock::time_point begin;
		std::chrono::steady_clock::time_point aux;
		std::chrono::milliseconds elapsed;
		bool paused;
		chrono();

		void reset();
		void pause();
		void resume();

		long long get_time_milliseconds();
		double get_time_seconds();
	};
}