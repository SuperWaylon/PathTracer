#pragma once

#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"
#include "Object.h"

#include <glm/glm.hpp>
#include <vector>
#include <memory>

class Scene
{
public:
	Scene() = default;

	void AddObject(std::unique_ptr<Object> object);
	void SetSky(const glm::vec3& top, const glm::vec3& bottom) { m_skyTop = top; m_skyBottom = bottom; }
	void Render(Framebuffer& framebuffer, Camera& camera, size_t numSamples = 1, int maxDepth = 10);

private:
	glm::vec3 Trace(const Ray& ray, int depth);
	glm::vec3 GetSkyColor(const Ray& ray) const;

private:
	std::vector<std::unique_ptr<Object>> m_objects;
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 1.0f, 1.0f, 1.0f };
};