#include "tasy_engine.hpp"
#include <string>
#include <iostream>

int main() {
    engine.init();
    while(engine.update()){}
    engine.cleanup();
}