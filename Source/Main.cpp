#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Ray.h"

#include <glm/glm.hpp>

glm::vec3 RayColor(const Ray& ray)
{
    // Unit direction, so y is in [-1, 1].
    glm::vec3 direction = glm::normalize(ray.direction);

    // Remap y from [-1, 1] to [0, 1].
    float t = (direction.y + 1.0f) * 0.5f;

    glm::vec3 white{ 1.0f, 1.0f, 1.0f };
    glm::vec3 skyBlue{ 0.5f, 0.7f, 1.0f };

    // t = 0 gives white, t = 1 gives sky blue.
    return glm::mix(white, skyBlue, t);
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    Framebuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    // Floating-point division, not integer.
    float aspectRatio = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);
    Camera camera(aspectRatio);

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

        framebuffer.Clear();

        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                // Pixel center, with V flipped (framebuffer origin is top-left, viewport is bottom-left).
                glm::vec2 uv{
                    (x + 0.5f) / WIDTH,
                    1.0f - ((y + 0.5f) / HEIGHT)
                };

                Ray ray = camera.GetRay(uv);
                glm::vec3 color = RayColor(ray);

                framebuffer.SetPixel(x, y, color);
            }
        }

        framebuffer.Update();
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}