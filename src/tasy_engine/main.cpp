#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

int main() {
    if (!tasy::engine::init()) {
        std::cerr << "No se ha podido inicializar TasyEngine";
        return EXIT_FAILURE;
    }

    while (tasy::engine::get_engine().update()) {}
    return tasy::engine::get_engine().cleanup() ? EXIT_SUCCESS : EXIT_FAILURE;
}
