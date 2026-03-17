#pragma once
#include <sol/sol.hpp>
#include <vector>
#include <functional>

#include "tasy_engine.hpp" // no puedo incluir tasy_engine, usar mejor el ecs para el add component

namespace tasy {

    class ComponentRegistry {
    private:
        // Alias: Un ParserFunc es una variable que guarda una función.
        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el motor.
        using ParserFunc = std::function<bool(sol::object, tasy::entity, tasy::engine*)>;

        // Vector de funciones guardadas
        std::vector<ParserFunc> parsers;

        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
        template<typename T>
        void register_single(tasy::engine* engine) { // HAY QUE COMPROBAR QUE NO SEA EL MISMO COMPONENTE
            tasy::component cmp_id = engine->register_component();

            parsers.push_back([cmp_id](sol::object lua_obj, tasy::entity ent, tasy::engine* eng) -> bool {
                if (lua_obj.is<T>()) {
                    T data = lua_obj.as<T>();// el engine dice A"gracias por este data" ahora hago yo add componet
                    //eng->add_component<T>(cmp_id, ent, data); esta linea va al engine
                    return true;
                }
                return false;
                });
        }

    public:
        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
        template<typename... Components>
        void register_all(tasy::engine* engine) {
            (register_single<Components>(engine), ...);
        }

        void parse_lua_components(sol::table lua_components, tasy::entity ent, tasy::engine* engine);
    };

}