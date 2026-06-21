#define SDL_MAIN_HANDLED
#include <SDL.h>

// this line is CRUCIAL for SDL 1.2 builds
#undef main

#include <stdio.h>
#include "Game\folly.h"

int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return -1;
    }

    folly game(argc, argv);
    int exitCode = game.exitCode();

    SDL_Quit();
    return exitCode;
}
