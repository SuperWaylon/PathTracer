#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    ray.origin = m_eye;

    glm::vec3 viewportPoint = m_lowerLeft + uv.x * m_horizontal + uv.y * m_vertical;
    ray.direction = viewportPoint - m_eye;

    return ray;
}

void Camera::CalculateViewport()
{
    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * m_aspectRatio;

    m_horizontal = m_right * viewportWidth;
    m_vertical = m_up * viewportHeight;

    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}