//#pragma once
//#include <sol/sol.hpp>
//#include <vector>
//#include <functional>
//#include <tasy_ecs.hpp>
//#include <unordered_set>
//#include <typeindex>
//
//namespace tasy {
//
//    class ComponentRegistry {
//    private:
//        tasy::ecs* my_ecs;
//
//        std::unordered_set<std::type_index> registered_types;
//
//        // Alias: Un ParserFunc es una variable que guarda una función.
//        // Esa función debe devolver un 'bool' y recibe: un trozo de Lua, una entidad y el ecs.
//        using ParserFunc = std::function<bool(sol::object, tasy::entity)>;
//
//        // Vector de funciones guardadas
//        std::vector<ParserFunc> parsers;
//
//        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
//        template<typename T>
//        void register_single() {
//
//            // Evitamos registrar el mismo tipo dos veces
//            if (registered_types.count(std::type_index(typeid(T))) > 0) {
//                return;
//            }
//            registered_types.insert(std::type_index(typeid(T)));
//
//            // Pedimos un ID nuevo al ECS
//            tasy::component cmp_id = my_ecs->register_component();
//
//            // Guardamos la funcion lambda
//            parsers.push_back([this, cmp_id](sol::object lua_obj, tasy::entity ent) -> bool {                if (lua_obj.is<T>()) {
//                    T data = lua_obj.as<T>();
//                    ecs_sys->add_component<T>(cmp_id, ent, data);
//                    return true;
//                }
//                return false;
//            });
//        }
//
//    public:
//        ComponentRegistry(tasy::ecs* ecs_ptr) : my_ecs(ecs_ptr) {}
//
//        // [TEMPLATE] C++ nos obliga a dejar la implementación aquí
//        template<typename... Components>
//        void register_all() {
//            (register_single<Components>(), ...);
//        }
//
//        void parse_lua_components(sol::table lua_components, tasy::entity ent);
//    };
//
//}