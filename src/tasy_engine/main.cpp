#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

#ifdef _DEBUG
namespace {
    struct CrtLeakChecker {
        CrtLeakChecker() {
            // Asegura que el debug-heap esté activado y que se haga dump al terminar
            int flags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
            flags |= _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF;
            _CrtSetDbgFlag(flags);

            // Hace que los reportes CRT vayan al Output de Visual Studio (Debug) y a stderr
            _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE);
            _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDERR);
            _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_DEBUG);
            _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);

            // Para depurar una asignación concreta: cuando conozcas el número de bloque, descomenta y ponlo.
            //_CrtSetBreakAlloc(3554); // break on the earliest reported leak
        }
    } g_crtLeakChecker;
}
#endif

int main() {

    // _CrtSetBreakAlloc(860380);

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
        std::cerr << "A game plugin could not be loaded, no se encuentra 'game_plugin.dll'\n";
        break;

    case tasy::FAILURE_SEARCH_INIT_GAME:
        std::cerr << "No se encuentra 'init_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_UPDATE_GAME:
        std::cerr << "No se encuentra 'update_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_END_GAME:
        std::cerr << "No se encuentra 'end_game' en el plugin\n";
        break;

    case tasy::FAILURE_SEARCH_FIXED_UPDATE_GAME:
        std::cerr << "No se encuentra 'fixed_update_game' en el plugin\n";
        break;

    case tasy::FAILURE_LOAD_INIT_GAME:
        std::cerr << "init_game returned with error\n";
        break;

    default:
        tasy::debugbreak_unreachable("Unknown initialization error");
    }

    if (init_return) {
        std::cerr << "No se ha podido inicializar TasyEngine";
        return EXIT_FAILURE;
    }

    while (tasy::engine::get_engine().update()) {}
    const bool released_ok = tasy::engine::get_engine().release();

#ifdef _DEBUG
    if (_CrtDumpMemoryLeaks()) {
        std::cerr << "[main] _CrtDumpMemoryLeaks: leaks detected (see report above)\n";
    } else {
        std::cerr << "[main] _CrtDumpMemoryLeaks: no leaks detected\n";
    }
#endif

    return released_ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
