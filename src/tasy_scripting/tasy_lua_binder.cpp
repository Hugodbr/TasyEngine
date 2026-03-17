#include "tasy_lua_binder.hpp"

namespace tasy {
    // le pasamos la maquina de lua
    void LuaBinder::init_lua(sol::state& lua) {

        // Abrimos las librerías estándar de Lua (para poder usar math, strings, etc en los scripts)
        lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string, sol::lib::table);

        // 'new_usertype' es la función de Sol3 que usamos para enseñar a lua nuestros componentes
        lua.new_usertype<tasy::node>("Node",
            sol::constructors<tasy::node(), tasy::node(tasy::node_id_t)>(),
            "node_id", &tasy::node::node_id
        );

        // aqui mas new_usertype con el resto de componentes
    }
}