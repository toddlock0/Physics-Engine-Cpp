#pragma once

#include "Ball.hpp"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstddef>
#include <mutex>
#include <thread>
#include <vector>

class Engine
{
public:
    Engine();
    ~Engine();

    FutureCollision findNextCollisionInSector(const int sectorX, const int sectorY, const double tickTimeRemaining) const;
    FutureCollision findNextCollision(const double tickTimeRemaining);

    void BuildSectorMap();
    void initializeBalls();
    void run();

private:
    void sectorSearchWorker(std::size_t workerIndex);

    std::vector<Ball> mBalls;
    std::vector<std::vector<std::vector<int>>> mSectorMap;
    std::vector<std::thread> mSectorWorkers;
    std::vector<FutureCollision> mWorkerBestCollisions;
    std::vector<int> mWorkerBestSectorIndices;
    std::atomic<int> mNextSector{0};
    std::mutex mSectorSearchMutex;
    std::condition_variable mSectorSearchWorkAvailable;
    std::condition_variable mSectorSearchComplete;
    std::size_t mSectorSearchGeneration = 0;
    std::size_t mCompletedSectorWorkers = 0;
    double mSectorSearchTimeRemaining = 0.0;
    bool mStopSectorWorkers = false;
    bool mClicked = false;
    Vector2 mMousePosition;
    std::chrono::steady_clock::time_point mNextTick =
        std::chrono::steady_clock::now();
    std::uint64_t mTickCount = 0;
    int mFrameCount = 0;
    int mCollisionCount = 0;
    std::chrono::steady_clock::time_point mNextSecond =
        std::chrono::steady_clock::now() +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            std::chrono::seconds(1));
};
