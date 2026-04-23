#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

int main() {
    auto& engine = tasy::engine::get_engine();
    try {
        engine.init();
        while (engine.update()) {}
        engine.cleanup();
    } catch (const tasy::tasy_fatal_error&) {
        try { engine.cleanup(); } catch (...) {}
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
