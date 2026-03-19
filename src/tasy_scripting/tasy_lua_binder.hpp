#pragma once

#include <sol/sol.hpp>

namespace tasy {

    class LuaBinder {
    public:
        // abrimos librerías estandar de lua y enseñamos a lua los componentes de nuestro motor
        static void init_lua(sol::state& lua);
    };

}