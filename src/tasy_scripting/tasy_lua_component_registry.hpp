// SUMMARY
// este script esta pensado para registrar los componentes y añadirlos al ecs 
#pragma once
#include <sol/sol.hpp>
#include <unordered_map>
#include <functional>
#include <tasy_ecs.hpp>
#include <unordered_set>
#include <typeindex>
#include <type_traits>
#include <utility>

namespace tasy {

    // Alias para que el código sea más legible. Es la función que pasaremos desde fuera.
    // Recibe la entidad y el componente ya parseado.
    template<typename T>
    using AddComponentFunc = std::function<void(tasy::entity, T)>;

    class ComponentRegistry {
    private:
        std::unordered_set<std::type_index> registered_types{};

        // Alias: Un ParserFunc es una variable que guarda una función.
        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el ecs.
        // XXX: modified 13/04/2006, takes mutable reference instead of copy, just in case
        using ParserFunc = std::function<bool(sol::object&, tasy::entity)>;

        // MAPA: Clave (String de Lua) -> Valor (La función Lambda)
        std::unordered_map<std::string, ParserFunc> parsers{};

    public:

        // Recibimos el nombre y la función Lambda que tiene las instrucciones
        template<typename T, typename AddFunc>
        void register_component_type(std::string lua_name, AddFunc&& add_func) {

            static_assert(std::is_invocable_v<AddFunc&, tasy::entity, T>,
                "register_component_type requires a callable with signature void(entity, T)");

            // Si ya existe ese nombre en el mapa, no hacemos nada
            if (parsers.find(lua_name) != parsers.end()) return; // MEJOR LANZAR ERROR TASY::ERROR

            // Guardamos la funcion lambda directamente en esa "palabra" del mapa
            parsers[std::move(lua_name)] = [
                add_component_func = std::forward<AddFunc>(add_func)
                // add_component_func = std::move(add_func)
            ](const sol::object& lua_obj, tasy::entity ent) -> bool {
                if (lua_obj.is<T>()) {
                    T data = lua_obj.as<T>();

                    // Llamamos a la función que nos han pasado por parámetro
                    // Esta función será la encargada de llamar al motor.
                    add_component_func(ent, data);
                    return true;
                }
                return false;
                };
        }

        // HACER UNA GENERICA QUE LO HAGA DE TODAS LAS ENTIDADES (llama a parse_lua_componetes)
        void parse_lua_components(sol::table lua_components, tasy::entity ent);

        void destroy();
    };

}