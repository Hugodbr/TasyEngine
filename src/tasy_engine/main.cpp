#include "tasy_engine.hpp"
#include <string>
#include <iostream>

int main() {
    tasy::engine engine{};
    engine.init();
    while(engine.update()){}
    engine.cleanup();
}