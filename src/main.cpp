#include "Game.h"
#include <algorithm>
Game *game = nullptr;
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    Game game;
    game.init("The Five Keys", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, false);

    const Uint64 targetFrameMs = 1000 / 60;
    Uint64 lastTicks = SDL_GetTicks64();

    while (game.running())
    {
        Uint64 framestart = SDL_GetTicks64();
        float dt = static_cast<float>(framestart - lastTicks) / 1000.0f;
        dt = std::clamp(dt, 0.0f, 0.05f);
        lastTicks = framestart;

        game.handleEvents();
        game.update(dt);
        game.render();

        Uint64 frameElapsed = SDL_GetTicks64() - framestart;
        if (frameElapsed < targetFrameMs)
        {
            SDL_Delay(static_cast<Uint32>(targetFrameMs - frameElapsed));
        }
    }
    game.clean();

    return 0;
}