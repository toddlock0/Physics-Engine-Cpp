#pragma once

#include "Ball.hpp"

#include <chrono>
#include <vector>
#include <thread>

class Engine
{
public:
    Engine();

    FutureCollision findNextCollisionInSector(const int sectorX, const int sectorY, const double tickTimeRemaining) const;
    FutureCollision findNextCollision(const double tickTimeRemaining) const;
    int FindClosestBallToMouse() const;

    void BuildSectorMap();
    void PopBusiestSector();
    void CorrectPositions();
    void initializeBalls();
    void run();

private:
    std::vector<Ball> mBalls;
    std::vector<std::vector<std::vector<int>>> mSectorMap;
    bool mMouseClicked = false;
    Vector2 mMousePosition{};
    int mBallCurrentlyFlicking = -1;
    std::chrono::steady_clock::time_point mNextTick =
        std::chrono::steady_clock::now();
    std::uint64_t mTickCount = 0;
    int mFrameCount = 0;
    int mCollisionCount = 0;   // per real-world second, for the FPS printout
    std::chrono::steady_clock::time_point mNextSecond =
        std::chrono::steady_clock::now() +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::seconds(1));
};
