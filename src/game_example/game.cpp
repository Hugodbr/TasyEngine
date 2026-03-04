#include <iostream>
#include <tasy_game_api.hpp>

namespace game {
	extern "C" {
		__declspec(dllexport) void init_game() {
			std::cout << "Hello from the game!" << std::endl;
		}
		__declspec(dllexport) void update_game() {
			//tasy::log("Hello from the game update!");
		}
		__declspec(dllexport) void end_game() {
			std::cout << "Goodbye from the game!" << std::endl;
		}
		__declspec(dllexport) void fixed_update_game() {
		}
	}
}