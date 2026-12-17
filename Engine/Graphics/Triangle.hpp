#pragma once

class Triangle
{
public:
    bool initialize();
    void render();
    void shutdown();

private:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int shaderProgram = 0;
};