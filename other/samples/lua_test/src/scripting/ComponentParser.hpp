#pragma once
#include <sol/sol.hpp>
#include <vector>
#include <functional>
#include <iostream>

class ComponentParser {
private:
    std::vector<std::function<bool(sol::object)>> parsers;

public:
    // Registers a single component type <T>
    template<typename T>
    void register_parser() {
        parsers.push_back([](sol::object comp) -> bool {
            if (comp.is<T>()) {
                T& data = comp.as<T>();
                
                // We can't log specific fields here (like x, y, etc.) because it's generic,
                // but we have the parsed data ready to be attached to the ECS entity.
                std::cout << "  - [Template Auto] Processed component of type " << typeid(T).name() << "\n";
                
                // Hook up the actual ECS here -> entity.add_component<T>(data);
                return true; 
            }
            return false;
        });
    }

    // Helper to register multiple components at once
    template<typename... Components>
    void register_all() {
        // C++17 fold expression: calls register_parser<T>() for each type in the pack
        (register_parser<Components>(), ...); 
    }

    void parse(sol::object comp) {
        for (auto& parser_func : parsers) {
            if (parser_func(comp)) return; // Stop if we found a match
        }
        std::cout << "  - [Warning] Unknown component.\n";
    }
};