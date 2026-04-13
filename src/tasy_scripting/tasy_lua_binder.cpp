#include "tasy_lua_binder.hpp"
// #include <lstate.h>

namespace tasy {
    // le pasamos la maquina de lua
    void LuaBinder::init_lua(sol::state& lua) {

        // Abrimos las librerías estándar de Lua (para poder usar math, strings, etc en los scripts)
        lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);
    }
}