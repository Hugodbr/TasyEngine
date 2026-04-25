#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

int main() {
    if (!tasy::engine::init()) {
        std::cerr << "Esto ha petao tio que tonto eres";
        return 1;
    }

    auto& engine = tasy::engine::get_engine();
    try {
        while (engine.update()) {}
        tasy::engine::release();
    } catch (const tasy::tasy_fatal_error&) {
        try { tasy::engine::release(); } catch (...) {}
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
