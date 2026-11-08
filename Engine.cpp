#include "Constants.hpp"
#include "Engine.hpp"

#include <iostream>
#include <raylib.h>

void Engine::initializeBalls()
{
    int index = 0;

    // Reserve enough memory for all the balls we will need to create
    mBalls.reserve(NUMBER_BALLS);
    while (mBalls.size() < NUMBER_BALLS)
    {
        // Create a ball with random starting coordinates and velocity
        Ball candidate_ball = Ball(index);

        // Check if it collides with any existing balls
        bool collides_with_existing = false;
        for (const auto& existing_ball : mBalls)
        {
            if (candidate_ball.SimpleCollides(existing_ball))
            {
                collides_with_existing = true;
                break;
            }
        }

        // Add it if it doesn't collide with any existing balls
        if (collides_with_existing == false)
        {
            mBalls.push_back(std::move(candidate_ball));
        }
        
        index++;
    }
}

void Engine::run()
{
    std::cout << "Hello, world!" << std::endl;

    initializeBalls();

    std::chrono::steady_clock::time_point startTime =
        std::chrono::steady_clock::now();

    while (true)
    {
        if (WindowShouldClose())
        {
            break;
        }

        for (auto& ball : mBalls)
        {
            ball.Move();
            ball.ApplyGravity();
        }

        std::chrono::steady_clock::time_point currentTime =
            std::chrono::steady_clock::now();

        if (currentTime < mNextTick)
        {
            std::this_thread::sleep_until(mNextTick);
        }

        mNextTick = startTime +
            std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                TICK_DURATION * static_cast<double>(++mTickCount));

        mFrameCount++;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        for (const auto& ball : mBalls)
        {
            DrawCircle(
                static_cast<int>(ball.positionX()),
                static_cast<int>(ball.positionY()),
                ball.radius(),
                BLUE);
        }

        EndDrawing();

        currentTime = std::chrono::steady_clock::now();
        if (currentTime >= mNextSecond)
        {
            std::cout << "FPS: " << mFrameCount << std::endl;
            mFrameCount = 0;
            mNextSecond += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::seconds(1));
        }
    }
}
