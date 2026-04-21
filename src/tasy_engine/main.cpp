#include "tasy_engine.hpp"
#include <string>
#include <iostream>

int main() {
    auto& engine = tasy::engine::get_engine();
    engine.init();
    while(engine.update()){}
    engine.cleanup();
}