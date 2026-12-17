#include "Renderer.hpp"
#include <GL/glew.h>
#include <iostream>


Triangle Renderer::triangle;

bool Renderer::initialize()
{
    GLenum result = glewInit();

    if (result != GLEW_OK)
    {
        std::cerr << "GLEW initialization error: "
                  << glewGetErrorString(result)
                  << std::endl;

        return false;
    }

    if (!triangle.initialize())
    {
        std::cerr << "Triangle initialization failed" << std::endl;
        return false;
    }

    std::cout << "GLEW initialized successfully" << std::endl;

    std::cout << "OpenGL version: "
              << glGetString(GL_VERSION)
              << std::endl;

    std::cout << "GLSL version: "
              << glGetString(GL_SHADING_LANGUAGE_VERSION)
              << std::endl;

    return true;
}

void Renderer::render()
{
    glClearColor(0.1f, 0.15f, 0.25f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    triangle.render();
}

void Renderer::shutdown()
{
    std::cout << "Renderer shutdown" << std::endl;
    triangle.shutdown();
}

void Renderer::setViewport(int width, int height)
{
    if (width <= 0 || height <= 0)
        return;

    glViewport(0, 0, width, height);
}