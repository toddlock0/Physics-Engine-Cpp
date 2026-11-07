#include "Constants.hpp"
#include "Engine.hpp"

#include <chrono>
#include <iostream>

using Clock = std::chrono::steady_clock;
using TimePoint = Clock::time_point;

void Engine::run() const
{
    std::cout << "Hello, world!" << std::endl;

    TimePoint nextTick = Clock::now();
    int i = 0;
    while (true)
    {
        std::cout << "Running... " << i++ << std::endl;

        nextTick += std::chrono::duration_cast<Clock::duration>(
            std::chrono::duration<double>(FRAMES_PER_SECOND_INVERTED)
        );
    }
}
