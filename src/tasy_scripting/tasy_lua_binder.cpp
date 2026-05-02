#include "tasy_lua_binder.hpp"
#include <iostream>
// #include <lstate.h>

namespace tasy {
    // le pasamos la maquina de lua
    bool LuaBinder::init_lua(sol::state& lua) {

        try {
            // Abrimos las librerías estándar de Lua (para poder usar math, strings, etc en los scripts)
            lua.open_libraries(sol::lib::base,
                sol::lib::math,
                sol::lib::string,
                sol::lib::table);
        }
        catch (const sol::error&) {
            std::cerr << "Lua error al abrir librerías:\n";
            return false;
        }

        return true;
    }
}