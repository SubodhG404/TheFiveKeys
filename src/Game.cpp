#include "Game.h"
#include <SDL2/SDL.h>
#include <iostream>
#include <algorithm>
#include <cmath>

Game::Game()
{
}

Game::~Game()
{
}

bool Game::overlapsObstacle(const SDL_Rect &candidate) const
{
    for (const SDL_Rect &obstacle : obstacles)
    {
        if (SDL_HasIntersection(&candidate, &obstacle))
            return true;
    }
    return false;
}

void Game::init(const char *title, int xpos, int ypos, int width, int height, bool fullscreen)
{
    int flags = 0;

    if (fullscreen)
    {
        flags = SDL_WINDOW_FULLSCREEN;
    }

    if (SDL_Init(SDL_INIT_EVERYTHING) == 0)
    {
        std::cout << "Subsystems Initialized" << std::endl;

        window = SDL_CreateWindow(title, xpos, ypos, width, height, flags);

        if (window)
        {
            std::cout << "Window Created" << std::endl;
        }

        else
            return;

        renderer = SDL_CreateRenderer(window, -1, 0);

        if (renderer)
        {
            SDL_SetRenderDrawColor(renderer, 169, 180, 164, 166);
            std::cout << "Renderer Created" << std::endl;
        }

        else
            return;

        SDL_Surface *surface = SDL_CreateRGBSurfaceWithFormat(
            0,   // flag = 0
            40,  // surface width
            100, // sruface height
            32,  // bits per pixel
            SDL_PIXELFORMAT_RGBA32);

        if (surface == nullptr)
        {
            std::cout << "Error Creating Suface!" << std::endl;
            return;
        }

        SDL_FillRect(surface, nullptr, // null ptr means fill the whole surface
                     SDL_MapRGBA(surface->format, 44, 255, 5, 100));

        // created surface, now to create texture

        testtexture = SDL_CreateTextureFromSurface(renderer, surface);

        SDL_FreeSurface(surface); // freed surface

        if (testtexture == nullptr)
        {
            std::cout << "Couldn't Create the texture" << std::endl;
            return;
        }

        obstacles.push_back(SDL_Rect{300, 300, 40, 40});
        obstacles.push_back(SDL_Rect{500, 500, 50, 60});
        obstacles.push_back(SDL_Rect{400, 300, 60, 90});

        isRunning = true;
    }

    else
    {
        isRunning = false;
    }
}

void Game::handleEvents()
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {

        switch (event.type)
        {
        case SDL_KEYDOWN:
            if (event.key.repeat == 0)
            {
                switch (event.key.keysym.sym)
                {
                case SDLK_w:
                    moveUp = true;
                    break;
                case SDLK_a:
                    moveLeft = true;
                    break;
                case SDLK_s:
                    moveDown = true;
                    break;
                case SDLK_d:
                    moveRight = true;
                    break;
                case SDLK_ESCAPE:
                    isRunning = false;
                    break;
                default:
                    break;
                }
            }
            break;

        case SDL_KEYUP:
            switch (event.key.keysym.sym)
            {
            case SDLK_w:
                moveUp = false;
                break;
            case SDLK_a:
                moveLeft = false;
                break;
            case SDLK_s:
                moveDown = false;
                break;
            case SDLK_d:
                moveRight = false;
                break;
            default:
                break;
            }
            break;
        case SDL_QUIT:
            isRunning = false;
            break;
        default:
            break;
        }
    }
}

void Game::update(float dt) // elapsed time
{
    const int margin = 40;
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);

    const int moveX = (moveRight ? 1 : 0) + (moveLeft ? -1 : 0);
    const int moveY = (moveDown ? 1 : 0) + (moveUp ? -1 : 0);

    float speed = player.getSpeed();

    if (moveX != 0 && moveY != 0)
    {
        speed = speed / sqrt(2);
    }

    const float dx = static_cast<float>(moveX) * speed * dt;
    const float dy = static_cast<float>(moveY) * speed * dt;

    const float maxMovement = std::max(std::abs(dx), std::abs(dy));
    int stepCount = std::max(1, static_cast<int>(std::ceil(maxMovement / 5.0f)));

    const float stepX = dx / stepCount;
    const float stepY = dy / stepCount;

    while (stepCount--)
    {
        const float nextX = std::clamp(
            player.getX() + stepX,
            static_cast<float>(margin),
            static_cast<float>(windowWidth - margin - player.getWidth()));

        const SDL_Rect candidateX{
            static_cast<int>(nextX),
            static_cast<int>(player.getY()),
            player.getWidth(),
            player.getHeight()};

        if (!overlapsObstacle(candidateX))
            player.setX(nextX);

        const float nextY = std::clamp(
            player.getY() + stepY,
            static_cast<float>(margin),
            static_cast<float>(windowHeight - margin - player.getHeight()));

        const SDL_Rect candidateY{
            static_cast<int>(player.getX()),
            static_cast<int>(nextY),
            player.getWidth(),
            player.getHeight()};

        if (!overlapsObstacle(candidateY))
            player.setY(nextY);
    }
}

void Game::render()
{

    SDL_SetRenderDrawColor(renderer, 30, 30, 35, 255);
    SDL_RenderClear(renderer);
    // we add stuff to render

    const int margin = 40;

    SDL_Rect roomRect = {
        margin,
        margin,
        windowWidth - margin * 2,
        windowHeight - margin * 2};

    SDL_SetRenderDrawColor(renderer, 180, 190, 175, 255);
    SDL_RenderDrawRect(renderer, &roomRect);

    for (const SDL_Rect &obstacle : obstacles)
    {
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderFillRect(renderer, &obstacle);
    }

    SDL_Rect Destination = {
        static_cast<int>(player.getX()),
        static_cast<int>(player.getY()),
        player.getWidth(),
        player.getHeight()};

    SDL_RenderCopy(
        renderer,
        testtexture,
        nullptr, // draw entire texture
        &Destination);

    SDL_RenderPresent(renderer);
}

void Game::clean()
{
    SDL_DestroyTexture(testtexture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    std::cout << "Game Cleaned" << std::endl;
}
