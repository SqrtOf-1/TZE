#include "Engine.hpp"
#include "Time.hpp"
#include "../Platform/Platform.hpp"
#include "../Graphics/Renderer.hpp"

#include <GLES3/gl31.h>

#include <iostream>
#include <chrono>
#include <thread>

Engine::Engine()
{
    running = false;
    platformInitialized = false;
}

bool Engine::initialize()
{
    std::cout << "engine initialization" << std::endl;

    if (!Platform::initialize())
    {
        std::cerr << "error while initailizing the platform" << std::endl;
        return false;
    }
    platformInitialized = true;
    running = true;

    if (!Renderer::initialize())
    {
        Platform::shutdown();
        platformInitialized = false;
        return false;
    }

    Time::initialize();

    return true;
}

void Engine::run()
{
    constexpr float fixedDeltaTime = 1.0f / 60.0f;
    const auto targetFrameTime = std::chrono::duration<double>(1.0 / 60.0);

    float accumulator = 0.0f;

    while (running)
    {

        if (!Platform::pollEvents())
        {
            running = false;
            break;
        }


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
    }
}

void Engine::update(float fixedDeltaTime)
{
    Vector3 direction(1.0f, 0.0f, 1.0f);

    player.move(direction, 2.0f, fixedDeltaTime);

    Vector3 position = player.getPosition();
}

void Engine::render()
{
    int width = 0;
    int height = 0;

    Platform::getWindowSize(width, height);

    Renderer::setViewport(width, height);
    Renderer::render();

    Platform::swapBuffers();
}

void Engine::shutdown()
{
    running = false;
    std::cout << "engine stop" << std::endl;
    if (platformInitialized)
    {
        Platform::shutdown();
        platformInitialized = false;
    }
}