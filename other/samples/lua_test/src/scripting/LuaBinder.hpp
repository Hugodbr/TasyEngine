#pragma once
#include <sol/sol.hpp>
#include "components/Transform.hpp"
#include "components/Mesh.hpp"

class LuaBinder {
public:
    static void bind_components(sol::state& lua) {
        lua.new_usertype<Transform>("Transform",
            sol::constructors<Transform(), Transform(float, float, float)>(),
            "x", &Transform::x,
            "y", &Transform::y,
            "rot", &Transform::rot
        );

        lua.new_usertype<Mesh>("Mesh",
            sol::constructors<Mesh(), Mesh(std::string)>(),
            "id", &Mesh::id
        );
    }
};