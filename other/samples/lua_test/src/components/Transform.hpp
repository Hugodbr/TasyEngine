#pragma once

struct Transform {
    float x = 0, y = 0, rot = 0;
    Transform() = default;
    Transform(float _x, float _y, float _rot) : x(_x), y(_y), rot(_rot) {}
};