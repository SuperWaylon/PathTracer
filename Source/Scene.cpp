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

			// intersection info
			HitRecord record;
			bool hit = false;
			float closestT = 1000.0f;

			// test the ray against each object, keeping the closest hit
			for (auto& object : m_objects)
			{
				if (object->Hit(ray, 0.0f, closestT, record))
				{
					closestT = record.t;
					hit = true;
				}
			}

			glm::vec3 color = hit ? record.color : GetSkyColor(ray);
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

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}