#include "tasy_lua_binder.hpp"
#include <tasy_error.hpp>
//#include <backend/component/tasy_node.hpp>
// Añade aquí los includes de los otros componentes base del motor (position, collider, etc.)

namespace tasy {

    // Implementación pesada en el .cpp
    void LuaBinder::bind_engine_api(sol::state& lua) {
        (void)lua;
        tasy::unimplemented_fail(
            "unimplemented error: this function contains commented example code of future usage"
        );
        // 1. Abrimos las librerías estándar de Lua
        //lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);

        //// 2. Bindeamos componentes CORE del motor
        //lua.new_usertype<tasy::node>("Node",
        //    sol::constructors<tasy::node(), tasy::node(tasy::node_id_t)>(),
        //    "node_id", &tasy::node::node_id
        //);

        // Ejemplo futuro:
        /*
        lua.new_usertype<tasy::position>("Position",
            sol::constructors<tasy::position(float, float)>(),
            "x", &tasy::position::x,
            "y", &tasy::position::y
        );
        */
    }

}