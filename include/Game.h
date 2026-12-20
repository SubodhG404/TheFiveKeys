#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <algorithm>
#include <cmath>
class Game
{

private:
    bool isRunning = false;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    SDL_Texture *testtexture = nullptr;
    std::vector<SDL_Rect> obstacles;
    // 2. Add another entry using braced initialization
    float playerX = 100.0f;
    float playerY = 100.0f;
    const float playerSpeed = 250.0f; // pixels per second
    bool moveUp = false;
    bool moveDown = false;
    bool moveLeft = false;
    bool moveRight = false;
    int windowWidth, windowHeight;
    int playerWidth = 20;
    int playerHeight = 50;

    bool overlapsObstacle(const SDL_Rect &candidate) const;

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