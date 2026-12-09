#pragma once

#include <glm/glm.hpp>

struct Ray
{
    glm::vec3 origin{ 0.0f };
    glm::vec3 direction{ 0.0f, 0.0f, -1.0f };

    Ray() = default;

    Ray(const glm::vec3& origin, const glm::vec3& direction)
        : origin(origin), direction(direction)
    {
    }

    glm::vec3 at(float t) const
    {
        return origin + direction * t;
    }

    glm::vec3 operator*(float t) const
    {
        return at(t);
    }
};

struct HitRecord
{
    glm::vec3 point{ 0.0f };   // intersection point
    glm::vec3 normal{ 0.0f };  // surface normal at the intersection
    float t{ 0.0f };           // ray parameter at the intersection
    glm::vec3 color{ 0.0f };   // color of the intersected object
};