
#include <SDL2/SDL.h>
#include <iostream>

int main(int argc, char *argv[])
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "SDL Initialization Failed: "
                  << SDL_GetError() << std::endl;
        return 1;
    }

    // Create game window
    SDL_Window *window = SDL_CreateWindow(
        "The Five Keys",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        1280,
        720,
        SDL_WINDOW_SHOWN);

    if (window == nullptr)
    {
        std::cout << "Window Creation Failed: "
                  << SDL_GetError() << std::endl;

        SDL_Quit();
        return 1;
    }

    // Keep window running
    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                running = false;
            }
        }

        SDL_Delay(10);
    }

    // Clean up
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
