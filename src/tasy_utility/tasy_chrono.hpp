#pragma once
#include <chrono>
#include <tasy_export.hpp>

namespace tasy {
	struct chrono {
		//***C++11 Style:***
		std::chrono::steady_clock::time_point begin;
		std::chrono::steady_clock::time_point aux;
		std::chrono::milliseconds elapsed;
		bool paused;
		TASY_MODULE_API chrono();

		TASY_MODULE_API void reset();
		TASY_MODULE_API void pause();
		TASY_MODULE_API void resume();

		TASY_MODULE_API long long get_time_milliseconds();
		TASY_MODULE_API double get_time_seconds();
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