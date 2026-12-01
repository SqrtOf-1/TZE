#pragma once

#include "Time.hpp"
#include "Player.hpp"

class Engine
{
public:
    Engine();

    void initialize();
    void run();
    void update(float fixedDeltaTime);
    void render();
    void shutdown();

private:
    bool running;
    Player player;
};