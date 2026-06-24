#pragma once

#include <sol/sol.hpp>

namespace tasy {

    class LuaBinder {
    public:
        //Open standard libs in Lua and teach Lua how to use components in Tasy
        static bool init_lua(sol::state& lua);
    };

}