//#pragma once
//#include <sol/sol.hpp>
//#include <vector>
//#include <functional>
//#include <ecs> // me falta incluir el ecs...
//
//namespace tasy {
//
//    class ComponentRegistry {
//    private:
//        // Alias: Un ParserFunc es una variable que guarda una función.
//        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el ecs.
//        using ParserFunc = std::function<bool(sol::object, tasy::entity, tasy::ecs*)>;
//
//        // Vector de funciones guardadas
//        std::vector<ParserFunc> parsers;
//
//        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
//        template<typename T>
//        void register_single(tasy::ecs* ecs_system) {
//
//            // Evitamos registrar el mismo tipo dos veces
//            if (registered_types.count(std::type_index(typeid(T))) > 0) {
//                return;
//            }
//            registered_types.insert(std::type_index(typeid(T)));
//
//            // Pedimos un ID nuevo al ECS
//            tasy::component cmp_id = ecs_system->register_component();
//
//            // Guardamos la funcion lambda, usando también el ecs_system
//            parsers.push_back([cmp_id](sol::object lua_obj, tasy::entity ent, tasy::ecs* ecs_sys) -> bool {
//                if (lua_obj.is<T>()) {
//                    T data = lua_obj.as<T>();
//                    ecs_sys->add_component<T>(cmp_id, ent, data);
//                    return true;
//                }
//                return false;
//            });
//        }
//
//    public:
//        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
//        template<typename... Components>
//        void register_all(tasy::ecs* ecs_system) {
//            (register_single<Components>(ecs_system), ...);
//        }
//
//        void parse_lua_components(sol::table lua_components, tasy::entity ent, tasy::ecs* ecs_system);
//    };
//
//}