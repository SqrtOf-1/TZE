#include "Time.hpp"
#include <chrono>

using Clock = std::chrono::steady_clock;

static Clock::time_point previousFrame;
static Clock::time_point frameStart;

static float delta = 0.0f;
static float frame = 0.0f;

void Time::initialize()
{
    previousFrame = Clock::now();
    frameStart = previousFrame;
    delta = 0.0f;
    frame = 0.0f;
}

void Time::update() //mesures time since beggining of previous frame
{
    frameStart = Clock::now();

    delta = std::chrono::duration<float>(
        frameStart - previousFrame
    ).count();

    previousFrame = frameStart;
}

void Time::finishFrame()
{
    auto frameEnd = Clock::now();

    frame = std::chrono::duration<float>(
        frameEnd - frameStart
    ).count();
}

float Time::deltaTime()
{
    return delta;
}

float Time::frameTime()
{
    return frame;
}

float Time::fps()
{
    return frame > 0.0f ? 1.0f / frame : 0.0f;
}