#include "tasy_engine.hpp"
#include <string>
#include <iostream>

tasy::engine engine{};

int main() {
    engine.init();
    while(engine.update()){}
    engine.cleanup();
}