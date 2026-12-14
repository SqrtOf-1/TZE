#include "Platform.hpp"
#include <SDL3/SDL.h>
#include <iostream>

bool Platform::initialize()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        std::cerr << "Erreur SDL : " << SDL_GetError() << std::endl;
        return false;
    }

    std::cout << "SDL initialisé" << std::endl;
    return true;
}

void Platform::shutdown()
{
    SDL_Quit();
    std::cout << "SDL arrêté" << std::endl;
}