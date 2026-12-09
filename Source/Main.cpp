#include "Renderer.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Scene.h"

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

    float aspectRatio = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);
    Camera camera(aspectRatio);

    Scene scene;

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

        // clear the framebuffer to black.
        framebuffer.Clear();

        // render the scene into the framebuffer.
        scene.Render(framebuffer, camera);

        // upload the pixel data to the SDL texture.
        framebuffer.Update();

        // display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}