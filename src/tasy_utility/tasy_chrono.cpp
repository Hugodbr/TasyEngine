#include "tasy_chrono.hpp"

namespace tasy {
	chrono::chrono() {
		begin = std::chrono::steady_clock::now();
		aux = begin;
		paused = false;
		elapsed = std::chrono::milliseconds(0);
	}
	void chrono::reset() {
		begin = std::chrono::steady_clock::now();
		aux = begin;
		paused = false;
		elapsed = std::chrono::milliseconds(0);
	}
	void chrono::pause() {
		if (paused) return;

		aux = std::chrono::steady_clock::now();
		paused = true;
	}
	void chrono::resume() {
		if (!paused) return;
		elapsed += std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - aux);
		paused = false;
	}

	long long chrono::get_time_milliseconds()
	{
		auto end = std::chrono::steady_clock::now();
		auto total_time = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin);
		total_time += elapsed;
		return total_time.count();
	}

	double chrono::get_time_seconds()
	{
		return get_time_milliseconds() / 1000.0;
	}

}