#include "Scene.h"
#include "Random.h"

#include <algorithm>
#include <execution>
#include <limits>
#include <numeric>

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

void Scene::Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples, int maxDepth)
{
	numSamples = std::max<size_t>(1, numSamples);

	std::vector<int> rows(framebuffer.GetHeight());
	std::iota(rows.begin(), rows.end(), 0);

	std::for_each(std::execution::par, rows.begin(), rows.end(), [&](int y)
		{
			for (int x = 0; x < framebuffer.GetWidth(); x++)
			{
				glm::vec3 color{ 0.0f };

				for (size_t i = 0; i < numSamples; i++)
				{
					glm::vec2 offset{ Random::GetFloat(), Random::GetFloat() };

					float u = (x + offset.x) / framebuffer.GetWidth();
					float v = 1.0f - ((y + offset.y) / framebuffer.GetHeight());

					Ray ray = camera.GetRay(glm::vec2{ u, v });
					color += Trace(ray, maxDepth);
				}

				framebuffer.SetPixel(x, y, color / static_cast<float>(numSamples));
			}
		});
}

glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
	if (depth == 0) return { 0.0f, 0.0f, 0.0f };

	HitRecord record;
	bool hit = false;
	float closest = std::numeric_limits<float>::infinity();
	for (auto& object : m_objects)
	{
		if (object->Hit(ray, 0.01f, closest, record))
		{
			closest = record.t;
			hit = true;
		}
	}

	if (hit)
	{
		glm::vec3 attenuation;
		Ray scatter;
		if (record.material->Scatter(ray, record, attenuation, scatter))
			return attenuation * Trace(scatter, depth - 1);

		return record.material->GetEmission();
	}

	return GetSkyColor(ray);
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	glm::vec3 direction = glm::normalize(ray.direction);

	float t = (direction.y + 1.0f) * 0.5f;

	return glm::mix(m_skyBottom, m_skyTop, t);
}