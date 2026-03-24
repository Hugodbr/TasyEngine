// SUMMARY
// este script esta pensado para registrar los componentes y añadirlos al ecs 
#pragma once
#include <sol/sol.hpp>
#include <unordered_map>
#include <functional>
#include <tasy_ecs.hpp>
#include <unordered_set>
#include <typeindex>

namespace tasy {

    // Alias para que el código sea más legible. Es la función que pasaremos desde fuera.
    // Recibe la entidad y el componente ya parseado.
    template<typename T>
    using AddComponentFunc = std::function<void(unsigned int, T)>; // unsigned int es tasy::entity

    class ComponentRegistry {
    private:
        std::unordered_set<std::type_index> registered_types;

        // Alias: Un ParserFunc es una variable que guarda una función.
        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el ecs.
        using ParserFunc = std::function<bool(sol::object, tasy::entity)>;

        // MAPA: Clave (String de Lua) -> Valor (La función Lambda)
        std::unordered_map<std::string, ParserFunc> parsers;

    public:
        ComponentRegistry() {}

        // Recibimos el nombre y la función Lambda que tiene las instrucciones
        template<typename T>
        void register_component_type(const std::string& lua_name, std::function<void(unsigned int, T)> add_func) {

            // Si ya existe ese nombre en el mapa, no hacemos nada
            if (parsers.find(lua_name) != parsers.end()) return; // MEJOR LANZAR ERROR TASY::ERROR

            // Guardamos la funcion lambda directamente en esa "palabra" del mapa
            parsers[lua_name] = [add_func](sol::object lua_obj, unsigned int ent) -> bool {
                if (lua_obj.is<T>()) {
                    T data = lua_obj.as<T>();

                    // Llamamos a la función que nos han pasado por parámetro
                    // Esta función será la encargada de llamar al motor.
                    add_func(ent, data);
                    return true;
                }
                return false;
            };
        }

        // HACER UNA GENERICA QUE LO HAGA DE TODAS LAS ENTIDADES (llama a parse_lua_componetes)
        void parse_lua_components(sol::table lua_components, tasy::entity ent);
    };

}