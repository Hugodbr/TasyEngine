#ifdef _DEBUG
#define _CRTDBG_MAP_ALLOC
#include <crtdbg.h>
#endif

#include "tasy_engine.hpp"
#include "tasy_error.hpp"
#include <cstdlib>

#ifdef _DEBUG
namespace {
    struct crt_leak_checker {
        crt_leak_checker() {
            // Ensures that debug-heap is active and data is dumped on shutdown.
            int flags = _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG);
            flags |= _CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF;
            _CrtSetDbgFlag(flags);

            // Redirects CRT reports to Visual Studio debug output and stderr.
            _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_DEBUG | _CRTDBG_MODE_FILE);
            _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDERR);
            _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_DEBUG);
            _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_DEBUG);

            // To debug an assignation: when block number is known, uncomment and write it down.
            //_CrtSetBreakAlloc(8354); // break on the earliest reported leak            
        }
    } g_crt_leak_checker;
}
#endif

int main() {

    auto init_return = tasy::engine::init();
    switch (init_return) {
    case tasy::NONE:
        break;

    case tasy::FAILURE_TASY_RENDERING:
        std::cerr << "Could not initialize tasy_rendering.\n";
        break;

    case tasy::FAILURE_TASY_AUDIO:
        std::cerr << "Could not initialize tasy_audio.\n";
        break;

    case tasy::FAILURE_TASY_INPUT:
        std::cerr << "Could not initialize tasy_input.\n";
        break;

    case tasy::FAILURE_TASY_PHYSICS_ENGINE:
        std::cerr << "Could not initialize tasy_physics.\n";
        break;

    case tasy::FAILURE_TASY_PHYSICS_SYSTEM:
        std::cerr << "Could not initialize tasy_physics_system.\n";
        break;

    case tasy::FAILURE_CREATE_SCENE:
        std::cerr << "Could not create physics scene.\n";
        break;

    case tasy::FAILURE_TASY_LUA:
        std::cerr << "Could not initialize lua systems.\n";
        break;

    case tasy::FAILURE_LOAD_GAMEPLUGIN:
        std::cerr << "A game plugin could not be loaded. 'game_plugin.dll' was not found.\n";
        break;

    case tasy::FAILURE_SEARCH_INIT_GAME:
        std::cerr << "'init_game()' could not be found in 'game_plugin.dll'\n";
        break;

    case tasy::FAILURE_SEARCH_UPDATE_GAME:
        std::cerr << "'update_game()' could not be found in 'game_plugin.dll'\n";
        break;

    case tasy::FAILURE_SEARCH_END_GAME:
        std::cerr << "'end_game()' could not be found in 'game_plugin.dll'\n";
        break;

    case tasy::FAILURE_SEARCH_FIXED_UPDATE_GAME:
        std::cerr << "'fixed_update_game()' could not be found in 'game_plugin.dll'\n";
        break;

    case tasy::FAILURE_LOAD_INIT_GAME:
        std::cerr << "init_game returned with error.\n";
        break;

    case tasy::FAILURE_LUA_VALIDATION:
        std::cerr << "One or more Lua assets failed component invariant validation. See log above.\n";
        break;

    default:
        tasy::debugbreak_unreachable("Unknown initialization error.\n");
    }

    if (init_return) {
        std::cerr << "Could not initialize ECStasy.\n";
        return EXIT_FAILURE;
    }

    while (tasy::engine::get_engine().update()) {}
    const bool released_ok = tasy::engine::get_engine().release();

    // Leak test
    // int* i = new int();
    // (void)i;

    return released_ok ? EXIT_SUCCESS : EXIT_FAILURE;
}
