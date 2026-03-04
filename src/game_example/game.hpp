#include <iostream>
#include <tasy_api.hpp>
#include <tasy_game_api.hpp>

namespace game {
	extern "C" {
		TASY_API void init_game() {
		}
		TASY_API void update_game() {
		}
		TASY_API void end_game() {
		}
		TASY_API void fixed_update_game() {
		}
	}
}