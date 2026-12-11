#include "Game.h"
#include <SDL2/SDL.h>
#include <iostream>
Game::Game()
{
}

Game::~Game()
{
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

        renderer = SDL_CreateRenderer(window, -1, 0);

        if (renderer)
        {
            SDL_SetRenderDrawColor(renderer, 169, 180, 164, 166);
            std::cout << "Renderer Created" << std::endl;
        }

        SDL_Surface *surface = SDL_CreateRGBSurfaceWithFormat(
            0,   // flag = 0
            40,  // surface width
            100, // sruface height
            32,  // bits per pixel
            SDL_PIXELFORMAT_RGBA32);

        if (surface == nullptr)
        {
            std::cout << "Error Creating Suface!" << std::endl;
        }

        SDL_FillRect(surface, nullptr, // null ptr means fill the whole surface
                     SDL_MapRGBA(surface->format, 44, 255, 5, 100));

        // created surface, now to create texture

        testtexture = SDL_CreateTextureFromSurface(renderer, surface);

        SDL_FreeSurface(surface); // freed surface

        if (testtexture == nullptr)
        {
            std::cout << "Couldn't Create the texture" << std::endl;
        }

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
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);
    if (moveUp)
        playerY -= playerSpeed * dt;
    if (moveDown)
        playerY += playerSpeed * dt;
    if (moveLeft)
        playerX -= playerSpeed * dt;
    if (moveRight)
        playerX += playerSpeed * dt;

    playerY = std::clamp(playerY, 0.0f, static_cast<float>(windowHeight - playerHeight));
    playerX = std::clamp(playerX, 0.0f, static_cast<float>(windowWidth - playerWidth));
}

void Game::render()
{

    SDL_RenderClear(renderer);
    // we add stuff to render
    SDL_Rect Destination = {
        static_cast<int>(playerX),
        static_cast<int>(playerY),
        playerWidth,
        playerHeight};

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
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_Quit();

    std::cout << "Game Cleaned" << std::endl;
}
