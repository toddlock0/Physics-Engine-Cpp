#include "Constants.hpp"
#include "Engine.hpp"

#include <iostream>

void Engine::initializeBalls()
{
    int index = 0;
    while (mBalls.size() < NUMBER_BALLS)
    {
        Ball candidate_ball = Ball(index);

        bool collides_with_existing = false;
        for (const auto& existing_ball : mBalls)
        {
            if (candidate_ball.SimpleCollides(existing_ball))
            {
                collides_with_existing = true;
                break;
            }
        }

        if (collides_with_existing == false)
        {
            mBalls.push_back(std::move(candidate_ball));
        }
        
        index++;
    }
}

void Engine::run()
{
    const auto tick_duration =
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::nanoseconds(TICK_DURATION_NS));

    std::cout << "Hello, world!" << std::endl;

    initializeBalls();

    int i = 0;
    while (true)
    {
        std::cout << "Running... " << i++ << std::endl;

        std::chrono::steady_clock::time_point currentTime =
            std::chrono::steady_clock::now();
        if (currentTime < mNextTick)
        {
            std::this_thread::sleep_until(mNextTick);
        }
        mNextTick += tick_duration;

        mFrameCount++;
        if (currentTime >= mNextSecond)
        {
            std::cout << "FPS: " << mFrameCount << std::endl;
            mFrameCount = 0;
            mNextSecond += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::seconds(1));
        }
    }
}
