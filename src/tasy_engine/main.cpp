#include "tasy_engine.hpp"
#include <string>
#include <iostream>

int main() {
    auto& engine = tasy::engine::get_engine();
    if (!engine.init()) {
        engine.cleanup();
        return EXIT_FAILURE;
    }
    while (engine.update()) {}
    return engine.cleanup() ? EXIT_SUCCESS : EXIT_FAILURE;
}
