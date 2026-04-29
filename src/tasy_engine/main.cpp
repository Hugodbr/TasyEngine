#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

int main() {
    auto init_return = tasy::engine::init();
    switch (init_return) {
    case tasy::NONE:
        break;

    case tasy::FAILURE_TASY_RENDERING:
        std::cerr << "No se ha podido inicializar el sistema de renderizado\n";
        break;

    case tasy::FAILURE_TASY_AUDIO:
        std::cerr << "No se ha podido inicializar el sistema de audio\n";
        break;

    case tasy::FAILURE_TASY_INPUT:
        std::cerr << "No se ha podido inicializar el sistema de Input\n";
        break;

    case tasy::FAILURE_TASY_PHYSICS_ENGINE:
        std::cerr << "No se ha podido inicializar las fisica\n";
        break;

    case tasy::FAILURE_TASY_PHYSICS_SYSTEM:
        std::cerr << "No se ha podido inicializar el sistema de fisica\n";
        break;

    case tasy::FAILURE_CREATE_SCENE:
        std::cerr << "No se ha podido crear la escena fisica\n";
        break;

    case tasy::FAILURE_TASY_LUA:
        std::cerr << "No se ha podido inicializar el sistema de Lua\n";
        break;

    case tasy::FAILURE_LOAD_GAMEPLUGIN:
        std::cerr << "A game plugin could not be loaded\n";
        break;

    case tasy::FAILURE_SEARCH_INIT_GAME:
        std::cerr << "No se encontró 'init_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_UPDATE_GAME:
        std::cerr << "No se encontró 'update_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_END_GAME:
        std::cerr << "No se encontró 'end_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_FIXED_UPDATE_GAME:
        std::cerr << "No se encontró 'fixed_update_game' en el plugin\n";
        break;

    case tasy::FAILURE_LOAD_INIT_GAME:
        std::cerr << "init_game falló durante la inicialización\n";
        break;

    default:
        tasy::unimplemented_fail("La inicialización ha fallado en algún punto sin especificar");

    }

    if (init_return) {
        std::cerr << "No se ha podido inicializar TasyEngine";
        return EXIT_FAILURE;
    }

    while (tasy::engine::get_engine().update()) {}
    return tasy::engine::get_engine().cleanup() ? EXIT_SUCCESS : EXIT_FAILURE;
}
