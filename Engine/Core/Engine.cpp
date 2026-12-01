#include "Engine.hpp"
#include "Time.hpp"

#include <iostream>
#include <chrono>
#include <thread>

Engine::Engine()
{
    running = false;
}

void Engine::initialize()
{
    running = true;
    Time::initialize();
}

void Engine::run()
{
    constexpr float fixedDeltaTime = 1.0f / 60.0f;
    const auto targetFrameTime = std::chrono::duration<double>(1.0 / 60.0);

    float accumulator = 0.0f;
    int frameCount = 0;

    while (running)
    {
        auto frameStart = std::chrono::steady_clock::now();

        Time::update();
        accumulator += Time::deltaTime(); //accumulation of real time to find out how many updates have to be done

        while (accumulator >= fixedDeltaTime)
        {
            update(fixedDeltaTime);
            accumulator -= fixedDeltaTime;
        } //potentially multiple updates each frame; simulations on fixed interval

        render(); // independant from the number of updates

        auto elapsed = std::chrono::steady_clock::now() - frameStart;

        if (elapsed < targetFrameTime)
        {
            std::this_thread::sleep_for(targetFrameTime - elapsed);
            //limit the loop's frequency
        }

        Time::finishFrame(); // mesures the total duration of a frame, wait included

        if (++frameCount % 60 == 0)
        {
            std::cout << "FPS : " << Time::fps()
                      << " | Frame time : "
                      << Time::frameTime() * 1000.0f
                      << " ms\n";
        }

        if (frameCount >= 1000)
        {
            running = false;
        }
    }
}

void Engine::update(float fixedDeltaTime)
{
    Vector3 direction(1.0f, 0.0f, 1.0f);

    player.move(direction, 2.0f, fixedDeltaTime);

    Vector3 position = player.getPosition();

    std::cout << "Position du joueur : " << position.x << ", " << position.y << ", " << position.z << '\n';
}

void Engine::render()
{
    std::cout << "Rendu de l'image" << std::endl;
}

void Engine::shutdown()
{
    running = false;
    std::cout << "Arret du moteur" << std::endl;
}