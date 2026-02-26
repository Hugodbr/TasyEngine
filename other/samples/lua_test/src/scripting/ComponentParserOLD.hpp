#pragma once
#include <sol/sol.hpp>
#include <vector>
#include <functional>
#include <iostream>
#include "components/Transform.hpp"
#include "components/Mesh.hpp"

class ComponentParser {
private:
    // A list of functions that attempt to parse a Lua object
    std::vector<std::function<bool(sol::object)>> parsers;

public:
    ComponentParser() {
        // Register the parser for the Transform component
        register_parser<Transform>([](Transform& t) {
            std::cout << "  - [Auto] Transform: [" << t.x << ", " << t.y << "] Rot: " << t.rot << "\n";
            // entity.add_component<Transform>(t);
        });

        // Register the parser for the Mesh component
        register_parser<Mesh>([](Mesh& m) {
            std::cout << "  - [Auto] Mesh: " << m.id << "\n";
        });
    }

    // Helper template function to easily register new components
    template<typename T>
    void register_parser(std::function<void(T&)> on_match) {
        parsers.push_back([on_match](sol::object comp) -> bool {
            if (comp.is<T>()) { // If the Lua object matches this C++ type...
                T& component_data = comp.as<T>();
                on_match(component_data); // Execute the associated logic
                return true; // Indicate that a match was successfully found and processed
            }
            return false;
        });
    }

    // Iterates through all registered parsers until one successfully matches the Lua object
    void parse(sol::object comp) {
        for (auto& parser_func : parsers) {
            if (parser_func(comp)) {
                return; // Stop searching once a match is found
            }
        }
        std::cout << "  - [Warning] Unknown component found in Lua.\n";
    }
};