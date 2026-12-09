#include "Scene.h"

void Scene::Render(Framebuffer& framebuffer, Camera& camera)
{
	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			// convert pixels to normalized uv coordinates
			float u = (x + 0.5f) / framebuffer.GetWidth();
			float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
			glm::vec2 uv{ u, v };

			// generate ray from camera through viewport
			Ray ray = camera.GetRay(uv);

			// get color from ray
			glm::vec3 color = GetSkyColor(ray);

			// set the framebuffer pixel
			framebuffer.SetPixel(x, y, color);
		}
	}
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 direction = glm::normalize(ray.direction);

	// remap y from [-1, 1] to [0, 1]
	float t = (direction.y + 1.0f) * 0.5f;

	// t = 0 gives the bottom color, t = 1 gives the top color
	return glm::mix(m_skyBottom, m_skyTop, t);
}