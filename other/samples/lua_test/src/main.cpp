#define SOL_ALL_SAFETIES_ON 1
#include <sol/sol.hpp>
#include <iostream>

#include "scripting/LuaBinder.hpp"
#include "scripting/ComponentParser.hpp"

int main() {
    std::cout << "[C++] Initializing Lua State..." << std::endl;

    sol::state lua;
    lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::table, sol::lib::os);

    // We loaded all the bindings at once
    LuaBinder::bind_components(lua);

    // We load the script
    sol::load_result script = lua.load_file("script.lua");
    if (!script.valid()) {
        sol::error err = script;
        std::cerr << "[Error] Lua: " << err.what() << std::endl;
        return -1;
    }

    ComponentParser parser;
    parser.register_all<Transform, Mesh>();
    
    // Procesamos
    sol::table entities = script();
    for (auto& pair : entities) {
        sol::table entity_data = pair.second;
        std::string name = entity_data.get_or<std::string>("name", "Unknown");
        std::cout << "Entity: " << name << "\n";

        sol::table components = entity_data["components"];
        for (auto& comp_pair : components) {
            sol::object comp = comp_pair.second;
            
            // BYE TO THE IF-ELSE -> We passed it to our parser
            parser.parse(comp);
        }
        std::cout << "------------------------\n";
    }

    return 0;
}