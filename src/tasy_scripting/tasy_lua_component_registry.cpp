//#include "tasy_lua_component_registry.hpp"
//
//namespace tasy {
//
//    void ComponentRegistry::parse_lua_components(sol::table lua_components, tasy::entity ent, tasy::ecs* ecs_system) {        // Iteramos por todo lo que traiga la tabla de Lua para esa entidad
//        for (auto& pair : lua_components) {
//            sol::object comp = pair.second;
//
//            // Probamos todas nuestras "recetas" a ver cuál encaja con este dato
//            for (auto& parser : parsers) {
//                if (parser(comp, ent, ecs_system)) {
//                    break; // ¡Bingo! Componente reconocido e inyectado. Pasamos al siguiente.
//                }
//            }
//        }
//    }
//
//}