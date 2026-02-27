#pragma once
#include <string>

struct Mesh {
    std::string id;
    Mesh() = default;
    Mesh(std::string _id) : id(_id) {}
};