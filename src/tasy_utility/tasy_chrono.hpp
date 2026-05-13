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

	inline std::string format_as_clock_min_sec(long long milliseconds) {
		long long minutes = milliseconds / 60000;
		long long seconds = (milliseconds % 60000) / 1000;
		return (minutes < 10 ? "0" : "") + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds);
	}
	inline std::string format_as_clock_min_sec_mill(long long milliseconds) {
		long long minutes = milliseconds / 60000;
		long long seconds = (milliseconds % 60000) / 1000;
		long long milli = (milliseconds % 1000) / 10;
		return (minutes < 10 ? "0" : "") + std::to_string(minutes) + ":" + (seconds < 10 ? "0" : "") + std::to_string(seconds) + ":"+std::to_string(milli);
	}
}