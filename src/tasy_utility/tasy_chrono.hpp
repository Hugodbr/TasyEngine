#pragma once
#include <chrono>
#include <string>

namespace tasy {
	struct chrono {
		//***C++11 Style:***
		std::chrono::steady_clock::time_point begin;
		std::chrono::steady_clock::time_point aux;
		std::chrono::milliseconds elapsed;
		bool paused;

		inline chrono() {
			begin = std::chrono::steady_clock::now();
			aux = begin;
			paused = false;
			elapsed = std::chrono::milliseconds(0);
		}

		inline void reset() {
			begin = std::chrono::steady_clock::now();
			aux = begin;
			paused = false;
			elapsed = std::chrono::milliseconds(0);
		}

		inline void pause() {
			if (paused) return;
			aux = std::chrono::steady_clock::now();
			paused = true;
		}

		inline void resume() {
			if (!paused) return;
			elapsed += std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - aux);
			paused = false;
		}

		inline long long get_time_milliseconds() {
			auto end = std::chrono::steady_clock::now();
			auto total_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);
			total_time += elapsed;
			return total_time.count();
		}

		inline double get_time_seconds() {
			return get_time_milliseconds() / 1000.0;
		}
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
