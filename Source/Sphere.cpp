#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
    float t;

    // check for a valid ray-sphere intersection
    if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
        return false;

    // store the intersection parameter
    hit.t = t;

    // intersection point
    hit.point = ray.at(t);

    // outward unit normal: (P - C) / r
    hit.normal = (hit.point - m_position) / m_radius;

    // object color
    hit.color = m_color;

    return true;
}