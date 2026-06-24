#include "tasy_lua_binder.hpp"
#include <iostream>


namespace tasy {
    bool LuaBinder::init_lua(sol::state& lua) {

        try {
            lua.open_libraries(sol::lib::base,
                sol::lib::math,
                sol::lib::string,
                sol::lib::table);
        }
        catch (const sol::error&) {
            std::cerr << "[LuaBinder::init_lua] Lua error when opening liberaries\n";
            return false;
        }

        return true;
    }
}