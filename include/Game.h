#pragma once
#include <SDL2/SDL.h>

class Game
{

private:
    bool isRunning = false;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int count = 0;

public:
    Game();
    ~Game();

    void init(const char *title, int xpos, int ypos, int width, int height, bool fullscreen);

    void handleEvents();
    void update(float dt);
    void render();
    void clean();
    bool running() { return isRunning; }
};