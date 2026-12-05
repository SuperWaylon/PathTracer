#include "Camera.h"

Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    // Rays start at the eye.
    ray.origin = m_eye;

    // Point on the viewport: start at lower-left, move u along horizontal, v along vertical.
    glm::vec3 viewportPoint = m_lowerLeft + uv.x * m_horizontal + uv.y * m_vertical;

    // direction = destination - origin (no normalization needed here)
    ray.direction = viewportPoint - m_eye;

    return ray;
}

void Camera::CalculateViewport()
{
    // Fixed height of 2, width follows the aspect ratio.
    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * m_aspectRatio;

    // Full-extent vectors across the viewport.
    m_horizontal = m_right * viewportWidth;
    m_vertical = m_up * viewportHeight;

    // Center is one unit forward from the eye; step left by half the width and down by half the height.
    m_lowerLeft = m_eye + m_forward - (m_horizontal * 0.5f) - (m_vertical * 0.5f);
}