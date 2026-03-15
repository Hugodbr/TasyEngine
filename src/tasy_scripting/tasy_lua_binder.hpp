#pragma once

#include <sol/sol.hpp>

namespace tasy {

    class LuaBinder {
    public:
        // Solo la declaración
        static void bind_engine_api(sol::state& lua);
    };

}