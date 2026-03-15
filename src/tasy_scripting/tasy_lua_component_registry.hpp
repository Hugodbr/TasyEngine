#pragma once

#include <sol/sol.hpp>
#include <vector>
#include <functional>
//#include <tasy_engine.hpp>

namespace tasy {
    // FIXME: rethink! inversion of control!
    class ComponentRegistry {
    private:
        //using ParserFunc = std::function<bool(sol::object, tasy::entity, tasy::engine*)>;
        //std::vector<ParserFunc> parsers;

        //// Las plantillas se quedan en el .hpp obligatoriamente
        //template<typename T>
        //void register_single(tasy::engine* engine) {
        //    tasy::component cmp_id = engine->register_component();

        //    parsers.push_back([cmp_id](sol::object lua_obj, tasy::entity ent, tasy::engine* eng) -> bool {
        //        if (lua_obj.is<T>()) {
        //            T data = lua_obj.as<T>();
        //            eng->add_component<T>(cmp_id, ent, data);
        //            return true;
        //        }
        //        return false;
        //        });
        //}

    public:
        // Las plantillas se quedan en el .hpp obligatoriamente
        //template<typename... Components>
        //void register_all(tasy::engine* engine) {
        //    (register_single<Components>(engine), ...);
        //}

        //// ¡Esta sí es una función normal! Solo la declaramos aquí.
        //void parse_lua_components(sol::table lua_components, tasy::entity ent, tasy::engine* engine);
    };

}