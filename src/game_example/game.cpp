#include <iostream>
//#include <tasy_game_api.hpp>
#include <tasy_engine.hpp>

namespace game {
	extern "C" {
		__declspec(dllexport) void init_game(tasy::engine* engine) {
			std::cout << "Hello from the game!" << std::endl;
		}
		__declspec(dllexport) void update_game(tasy::engine* engine) {
			//tasy::log("Hello from the game update!");
		}
		__declspec(dllexport) void end_game(tasy::engine* engine) {
			std::cout << "Goodbye from the game!" << std::endl;
		}
		__declspec(dllexport) void fixed_update_game(tasy::engine* engine) {
		}
	}
}