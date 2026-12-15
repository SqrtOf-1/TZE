#pragma once
#include <SDL3/SDL.h>

class Platform
{
public:
    static bool initialize();
    static void shutdown();

    static bool pollEvents();

private:
    static SDL_Window *window;
    static SDL_GLContext glContext;
};