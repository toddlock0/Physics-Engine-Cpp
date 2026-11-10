#pragma once

#include "Ball.hpp"

#include <chrono>
#include <vector>
#include <thread>

class Engine
{
public:
    FutureCollision findNextWallCollision(const double tickTimeRemaining) const;
    FutureCollision findNextBallCollision(const double tickTimeRemaining) const;
    FutureCollision findNextCollision(const double tickTimeRemaining) const;
    void initializeBalls();
    void run();

private:
    std::vector<Ball> mBalls;
    std::chrono::steady_clock::time_point mNextTick =
        std::chrono::steady_clock::now();
    std::uint64_t mTickCount = 0;
    int mFrameCount = 0;
    std::chrono::steady_clock::time_point mNextSecond =
        std::chrono::steady_clock::now() +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::seconds(1));
};
