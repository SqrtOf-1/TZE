#pragma once
#include "Triangle.hpp"

class Renderer
{
public:
    static bool initialize();
    static void setViewport(int width, int height);
    static void render();
    static void shutdown();

private:
    static Triangle triangle;
};