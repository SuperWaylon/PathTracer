#pragma once

#include <glm/glm.hpp>
#include <cmath>
#include <random>

namespace Random
{
    inline std::mt19937& Engine()
    {
        static thread_local std::mt19937 engine{ std::random_device{}() };
        return engine;
    }

    inline float Float()
    {
        static thread_local std::uniform_real_distribution<float> dist{ 0.0f, 1.0f };
        return dist(Engine());
    }

    inline float Float(float min, float max) { return min + (max - min) * Float(); }

    inline float GetFloat() { return Float(); }
    inline float GetFloat(float min, float max) { return Float(min, max); }

    inline glm::vec3 OnUnitSphere()
    {
        static thread_local std::normal_distribution<float> dist{ 0.0f, 1.0f };
        glm::vec3 v{ dist(Engine()), dist(Engine()), dist(Engine()) };
        float len2 = glm::dot(v, v);
        if (len2 < 1e-12f) return glm::vec3{ 0, 1, 0 };
        return v / std::sqrt(len2);
    }
}