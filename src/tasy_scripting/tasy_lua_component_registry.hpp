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

    template<typename T>
    using AddComponentFunc = std::function<void(tasy::entity, T)>;

    class ComponentRegistry {
    private:
        std::unordered_set<std::type_index> registered_types{};

        using ParserFunc = std::function<bool(sol::object&, tasy::entity)>;

        std::unordered_map<std::string, ParserFunc> parsers{};

    public:

        // We use the name and the function to create the component
        template<typename T>
        void register_component_type(std::string lua_name, std::function<void(tasy::entity, T&&)> add_func) {

            static_assert(std::is_invocable_v<std::function<void(tasy::entity, T&&)>&, tasy::entity, T&&>,
                "[tasy_lua_component_registry:register_component_type] requires a callable with signature void(entity, T&&)");

            if (parsers.find(lua_name) != parsers.end()) return; 

            parsers[std::move(lua_name)] = [functor = std::forward<std::function<void(tasy::entity, T&&)>>(add_func)](const sol::object& lua_obj, tasy::entity ent) -> bool {
                if (lua_obj.is<T>()) {
                    T component = lua_obj.as<T>();
                    // Use the function
                    std::invoke(functor, ent, std::move(component));
                    return true;
                }
                return false;
                };
        }

        // We use the name and the function to create the component
        template<typename T>
        void register_component_type(std::string lua_name, std::function<bool(tasy::entity, T&&)> add_func) {

            static_assert(std::is_invocable_v<std::function<bool(tasy::entity, T&&)>&, tasy::entity, T&&>,
                "[tasy_lua_component_registry:register_component_type] requires a callable with signature void(entity, T&&)");

            if (parsers.find(lua_name) != parsers.end()) return;

            parsers[std::move(lua_name)] = [functor = std::forward<std::function<bool(tasy::entity, T&&)>>(add_func)](const sol::object& lua_obj, tasy::entity ent) -> bool {
                if (lua_obj.is<T>()) {
                    T component = lua_obj.as<T>();
                    // Use the function
                    return std::invoke(functor, ent, std::move(component));
                }
                return false;
                };
        }

        bool parse_lua_components(sol::table lua_components, tasy::entity ent, std::unordered_set<std::string>& parsed_names, int level = 0);

        // True if a Lua component name has a registered parser (used to flag unknown/misspelled component keys).
        bool is_registered(const std::string& lua_name) const { return parsers.find(lua_name) != parsers.end(); }

        void destroy();
    };

}