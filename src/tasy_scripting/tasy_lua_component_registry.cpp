#include "tasy_lua_component_registry.hpp"

namespace tasy {

    void ComponentRegistry::parse_lua_components(sol::table lua_components, tasy::entity ent) { // Iteramos por todo lo que traiga la tabla de Lua para esa entidad
        for (auto& pair : lua_components) {
            // Obtenemos el nombre que el diseñador ha escrito en Lua (ej: "position")
            std::string comp_name = pair.first.as<std::string>();
            sol::object comp_data = pair.second;

            // Lo buscamos directamente en el mapa O(1)
            auto it = parsers.find(comp_name);

            if (it != parsers.end()) {
                // Encontrado! Ejecutamos su lambda
                it->second(comp_data, ent);
            }
            else {
                // Si el diseñador escribe un nombre mal en Lua, le avisamos
                std::cout << "ATENCION: Componente '" + comp_name + "' no esta registrado en el C++ del motor.";
            }
        }
    }

}