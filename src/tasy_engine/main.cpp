#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

int main() {
    if (!tasy::engine::init()) {
        std::cerr << "No se ha podido inicializar TasyEngine";
        engine.cleanup();
        return EXIT_FAILURE;
    }

    while (engine.update()) {}
    return engine.cleanup() ? EXIT_SUCCESS : EXIT_FAILURE;
}
