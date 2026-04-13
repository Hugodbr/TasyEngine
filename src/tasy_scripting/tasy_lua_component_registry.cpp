#include "tasy_lua_component_registry.hpp"

namespace tasy {


    void ComponentRegistry::parse_lua_components(sol::table lua_components, tasy::entity ent) {
        static const std::vector<std::string> ordered_components = {
            "position",
            "orientation",
            "velocity",
            "node",
            "rendering_entity",
            "scale",
            "light",
            "particle_generator",
            "camera",
            "speaker",
            "bank",
            "event",
            "listener",
            "rect",
            "image2d",
            "button",
            "rigidbody_static",
            "rigidbody_dynamic",
            "rigidbody_kinematic",
            "collider_box",
            "collider_sphere",
            "collider_capsule",
            "collider_plane",
            "sensor_box",
            "sensor_sphere",
            "sensor_capsule",
            "collision_data"
        };

        for (const auto& comp_name : ordered_components) {
            sol::object comp_data = lua_components[comp_name];
            if (!comp_data.valid() || comp_data == sol::nil) {
                continue;
            }
            std::cout << "Parsing component " << comp_name << "\n";

            auto it = parsers.find(comp_name);
            if (it != parsers.end()) {
                it->second(comp_data, ent);
            }
            else {
                std::cout << "ATENCION: Componente '" << comp_name
                    << "' no esta registrado en el C++ del motor.\n";
            }
        }

        // Optional: detect unknown keys
        for (auto& pair : lua_components) {
            std::string comp_name = pair.first.as<std::string>();
            if (std::find(ordered_components.begin(), ordered_components.end(), comp_name) == ordered_components.end()) {
                std::cout << "ATENCION: Componente '" << comp_name
                    << "' no esta en la lista de parseo ordenado.\n";
            }
        }
    }


    /*// Iteramos por todos los componentes que traiga la tabla para esa entidad
    void ComponentRegistry::parse_lua_components(sol::table lua_components, tasy::entity ent) {
        lua_components.
        for (auto& pair : lua_components) {
            // Obtenemos el nombre que el diseñador ha escrito en Lua (ej: "position")
            std::string comp_name = pair.first.as<std::string>();
            sol::object comp_data = pair.second;
            std::cout << "comp_name: " + comp_name + "\n";

            // Lo buscamos directamente en el mapa O(1)
            auto it = parsers.find(comp_name);

            if (it != parsers.end()) {
                // Encontrado! Ejecutamos su lambda
                it->second(comp_data, ent);
            }
            else {
                // Si el diseñador escribe un nombre mal en Lua, le avisamos
                std::cout << "ATENCION: Componente '" + comp_name + "' no esta registrado en el C++ del motor.";
            }
        }
    }*/

    void ComponentRegistry::destroy() {
        parsers.clear();
        registered_types.clear();
    }
}