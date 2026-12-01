#pragma once

class Time
{
public:
    static void initialize();
    static void update();
    static void finishFrame();

    static float deltaTime();
    static float frameTime();
    static float fps();
};