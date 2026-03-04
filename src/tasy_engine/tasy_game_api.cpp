#include "tasy_game_api.hpp"
#include <iostream>
namespace tasy {
	void log(const char* c){
		std::cout << c << '\n';
	}
	void log(const std::string& s) {
		std::cout << s << '\n';
	}
}