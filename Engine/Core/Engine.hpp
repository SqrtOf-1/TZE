#pragma once

#include "Time.hpp"
#include "../Game/Player.hpp"



class Engine
{
public:
    Engine();

    bool initialize();
    void run();
    void update(float fixedDeltaTime);
    void render();
    void shutdown();

private:
    bool running;
    Player player;
    bool platformInitialized = false;
};