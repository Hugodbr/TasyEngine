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

    class ComponentRegistry {
    private:
        tasy::ecs* my_ecs;

        std::unordered_set<std::type_index> registered_types;

        // Alias: Un ParserFunc es una variable que guarda una función.
        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el ecs.
        using ParserFunc = std::function<bool(sol::object, tasy::entity)>;

        // MAPA: Clave (String de Lua) -> Valor (La función Lambda)
        std::unordered_map<std::string, ParserFunc> parsers;

    public:
        ComponentRegistry(tasy::ecs* ecs_ptr) : my_ecs(ecs_ptr) {}

        // registramos uno a uno dándole el nombre exacto de Lua
        template<typename T>
        void register_component_type(const std::string& lua_name) {

            // Si ya existe ese nombre en el mapa, no hacemos nada
            if (parsers.find(lua_name) != parsers.end()) return;

            // Pedimos un ID nuevo al ECS
            tasy::component cmp_id = my_ecs->register_component();

            // Guardamos la funcion lambda directamente en esa "palabra" del mapa
            parsers[lua_name] = [this, cmp_id](sol::object lua_obj, tasy::entity ent) -> bool {
                if (lua_obj.is<T>()) {
                    T data = lua_obj.as<T>();
                    my_ecs->add_component<T>(cmp_id, ent, data);
                    return true;
                }
                return false;
                };
        }

        void parse_lua_components(sol::table lua_components, tasy::entity ent);
    };

}