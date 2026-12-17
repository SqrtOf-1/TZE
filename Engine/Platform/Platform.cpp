#include "Platform.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <GLES3/gl31.h>


SDL_Window* Platform::window = nullptr;
SDL_GLContext Platform::glContext = nullptr;

bool Platform::initialize()
{
    std::cout << "Before SDL_Init" << std::endl;

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        std::cerr << "SDL error: " << SDL_GetError() << std::endl;
        return false;
    }

    std::cout << "After SDL_Init" << std::endl;

    //idk why but they cause a segfault :(
    // SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    // SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    // SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);

    std::cout << "Before SDL_CreateWindow" << std::endl;

    window = SDL_CreateWindow(
        "Tiny Zelda Engine",
        1280,
        720,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_OPENGL
    );

    std::cout << "After SDL_CreateWindow" << std::endl;

    if (window == nullptr)
    {
        std::cerr << "Window error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return false;
    }

    std::cout << "Before SDL_GL_CreateContext" << std::endl;

    glContext = SDL_GL_CreateContext(window);

    if (glContext == nullptr)
    {
        std::cerr << "Context error: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        window = nullptr;
        SDL_Quit();
        return false;
    }

    std::cout << "After SDL_GL_CreateContext" << std::endl;

    std::cout << "OpenGL version: "
              << glGetString(GL_VERSION) << std::endl;

    std::cout << "GLSL version: "
              << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

    std::cout << "SDL window and OpenGL context successfully created"
              << std::endl;

    return true;
}

void Platform::shutdown()
{
    if (glContext != nullptr)
    {
        SDL_GL_DestroyContext(glContext);
        glContext = nullptr;
    }

    if (window != nullptr)
    {
        SDL_DestroyWindow(window);
        window = nullptr;
    }

    SDL_Quit();

    std::cout << "SDL stopped" << std::endl;
}

bool Platform::pollEvents()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            return false;
        }
    }

    return true;
}

void Platform::swapBuffers()
{
    SDL_GL_SwapWindow(window);
}
void Platform::getWindowSize(int& width, int& height)
{
    SDL_GetWindowSizeInPixels(window, &width, &height);
}