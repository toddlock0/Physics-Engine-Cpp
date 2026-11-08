#include "Constants.hpp"
#include "Engine.hpp"

#include <iostream>

void Engine::initializeBalls()
{
    for (int i = 0; i < NUMBER_BALLS; ++i)
    {
        mBalls.emplace_back(i);
    }
}

void Engine::run()
{
    const auto tick_duration =
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::milliseconds(TICK_DURATION_MS));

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
