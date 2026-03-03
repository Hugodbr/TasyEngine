
#include <fstream>
#include <iostream>
#include <tasy_api.hpp>

namespace game {
	static std::fstream fd;
	extern "C" {
		TASY_API void init_game() {
			fd = std::fstream("game_log.txt");
			fd << "Game INIT\n";
		}
		TASY_API void update_game() {
			fd << "Game UPDATE\n";
		}
		TASY_API void end_game() {
			fd << "Game END\n";
			fd.close();
		}
		TASY_API void fixed_update_game() {
			fd << "Game FIXED update\n";
		}
	}
}