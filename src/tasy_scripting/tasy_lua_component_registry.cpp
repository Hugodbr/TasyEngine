#include "tasy_lua_component_registry.hpp"

namespace tasy {

    // Iterate on all the components on that table
    bool ComponentRegistry::parse_lua_components(sol::table lua_components, tasy::entity ent, int level) {

        for (auto& pair : lua_components) {
            // Obtain the name of the component
            std::string comp_name = pair.first.as<std::string>();
            sol::object comp_data = pair.second;
            for (int i = 0; i < level; ++i) {
                std::cout << "    ";
            }

            // Search in the map
            auto it = parsers.find(comp_name);

            if (it != parsers.end()) {
                // If found, we use the lambda function
                if (!it->second(comp_data, ent)) {
                    return false;
                }
            }
            else {
                // Else, the name might be a mistake, so we tell the user
                std::cout << "[ComponentRegistry::parse_lua_components] WARNING: Component '" + comp_name + "' is not registered in the engine.";
                return false;
            }
        }
        return true;
    }

    void ComponentRegistry::destroy() {
        parsers.clear();
        registered_types.clear();
    }
}