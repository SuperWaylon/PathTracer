#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"
#include "Material.h"
#include "Sphere.h"
#include "Plane.h"

#include <memory>

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    constexpr size_t NUM_SAMPLES = 50;   
    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    float aspectRatio = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);
    Camera camera(aspectRatio);

    Scene scene;

    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    auto redMaterial = std::make_shared<Lambertian>(glm::vec3{ 1.0f, 0.2f, 0.2f });
    auto metalMaterial = std::make_shared<Metal>(glm::vec3{ 0.9f, 0.9f, 0.9f }, 0.1f);

    auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.5f);
    auto coloredGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.3f);

    auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 2.0f, 0.0f, 0.0f }, 3.0f);

    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0, -2, 0 }, glm::vec3{ 0, 1, 0 }, groundMaterial));

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, -1.0f, -5.0f }, 1.0f, metalMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -0.8f, -1.5f, -3.0f }, 0.5f, redMaterial));

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.5f, -0.5f, -5.0f }, 1.5f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, -1.0f, -3.5f }, 1.0f, coloredGlassMaterial));

    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 3.0f, -6.0f }, 1.5f, whiteLightMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 4.0f, 0.0f, -6.0f }, 1.0f, redLightMaterial));

     scene.Render(framebuffer, camera, NUM_SAMPLES);

    bool quit = false;
    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}