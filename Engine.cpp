#include "Constants.hpp"
#include "Collision.hpp"
#include "Engine.hpp"

#include <algorithm>
#include <iostream>
#include <limits>
#include <raylib.h>

namespace
{
constexpr int SECTOR_SEARCH_CHUNK_SIZE = 4;
}

Engine::Engine()
{
    // Reserve memory for sector map
    mSectorMap.resize(NUMBER_X_SEARCH_SECTORS);
    for (auto& xSector : mSectorMap)
    {
        xSector.resize(NUMBER_Y_SEARCH_SECTORS);
    }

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
            index++;
        }
    }

    const int sectorCount = NUMBER_X_SEARCH_SECTORS * NUMBER_Y_SEARCH_SECTORS;
    const unsigned int availableThreads = std::thread::hardware_concurrency();
    const std::size_t workerCount = std::min(
        static_cast<std::size_t>(std::max(1u, availableThreads)),
        static_cast<std::size_t>(sectorCount));

    mWorkerBestCollisions.assign(
        workerCount,
        FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1));
    mWorkerBestSectorIndices.assign(workerCount, -1);
    mSectorWorkers.reserve(workerCount);

    try
    {
        for (std::size_t workerIndex = 0; workerIndex < workerCount; workerIndex++)
        {
            mSectorWorkers.emplace_back(&Engine::sectorSearchWorker, this, workerIndex);
        }
    }
    catch (...)
    {
        {
            std::lock_guard<std::mutex> lock(mSectorSearchMutex);
            mStopSectorWorkers = true;
        }
        mSectorSearchWorkAvailable.notify_all();
        for (std::thread& worker : mSectorWorkers)
        {
            worker.join();
        }
        throw;
    }
}

Engine::~Engine()
{
    {
        std::lock_guard<std::mutex> lock(mSectorSearchMutex);
        mStopSectorWorkers = true;
    }
    mSectorSearchWorkAvailable.notify_all();

    for (std::thread& worker : mSectorWorkers)
    {
        worker.join();
    }
}

FutureCollision Engine::findNextCollisionInSector(const int sectorX, const int sectorY, const double tickTimeRemaining) const
{
    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    for (int i = 0; i < mSectorMap[sectorX][sectorY].size(); i++)
    {
        for (int p = i + 1; p < mSectorMap[sectorX][sectorY].size(); p++)
        {
            FutureCollision ballCollision = mBalls[mSectorMap[sectorX][sectorY][i]].FutureCollides(mBalls[mSectorMap[sectorX][sectorY][p]], tickTimeRemaining);
            if (ballCollision.mTime < earliestCollision.mTime)
            {
                earliestCollision = ballCollision;
            }
        }
    }

    return earliestCollision;
}

FutureCollision Engine::findNextCollision(const double tickTimeRemaining)
{
    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    // Find earliest wall collision
    for (const auto& ball : mBalls)
    {
        FutureCollision wallCollision = ball.WallCollides(tickTimeRemaining);
        if (wallCollision.mTime < earliestCollision.mTime)
        {
            earliestCollision = wallCollision;
        }
    }

    {
        std::lock_guard<std::mutex> lock(mSectorSearchMutex);
        mSectorSearchTimeRemaining = tickTimeRemaining;
        mCompletedSectorWorkers = 0;
        mNextSector.store(0, std::memory_order_relaxed);
        ++mSectorSearchGeneration;
    }
    mSectorSearchWorkAvailable.notify_all();

    {
        std::unique_lock<std::mutex> lock(mSectorSearchMutex);
        mSectorSearchComplete.wait(lock, [this]
        {
            return mCompletedSectorWorkers == mSectorWorkers.size();
        });
    }

    int earliestSectorIndex = NUMBER_X_SEARCH_SECTORS * NUMBER_Y_SEARCH_SECTORS;
    for (std::size_t workerIndex = 0; workerIndex < mWorkerBestCollisions.size(); workerIndex++)
    {
        const FutureCollision& sectorCollision = mWorkerBestCollisions[workerIndex];
        const int sectorIndex = mWorkerBestSectorIndices[workerIndex];
        if ((sectorCollision.mTime < earliestCollision.mTime)
            || ((sectorCollision.mTime == earliestCollision.mTime)
                && (sectorCollision.mType == CollisionType::BallToBall)
                && (earliestCollision.mType == CollisionType::BallToBall)
                && (sectorIndex < earliestSectorIndex)))
        {
            earliestCollision = sectorCollision;
            earliestSectorIndex = sectorIndex;
        }
    }
    return earliestCollision;
}

void Engine::sectorSearchWorker(const std::size_t workerIndex)
{
    std::size_t observedGeneration = 0;

    while (true)
    {
        double tickTimeRemaining = 0.0;
        {
            std::unique_lock<std::mutex> lock(mSectorSearchMutex);
            mSectorSearchWorkAvailable.wait(lock, [this, observedGeneration]
            {
                return mStopSectorWorkers || (mSectorSearchGeneration != observedGeneration);
            });

            if (mStopSectorWorkers)
            {
                return;
            }

            observedGeneration = mSectorSearchGeneration;
            tickTimeRemaining = mSectorSearchTimeRemaining;
        }

        FutureCollision earliestSectorCollision =
            FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
        int earliestSectorIndex = -1;

        int sectorIndex = mNextSector.fetch_add(SECTOR_SEARCH_CHUNK_SIZE, std::memory_order_relaxed);
        const int sectorCount = NUMBER_X_SEARCH_SECTORS * NUMBER_Y_SEARCH_SECTORS;
        while (sectorIndex < sectorCount)
        {
            const int chunkEnd = std::min(sectorIndex + SECTOR_SEARCH_CHUNK_SIZE, sectorCount);
            for (int currentSector = sectorIndex; currentSector < chunkEnd; currentSector++)
            {
                const int sectorX = currentSector / NUMBER_Y_SEARCH_SECTORS;
                const int sectorY = currentSector % NUMBER_Y_SEARCH_SECTORS;
                const FutureCollision sectorCollision =
                    findNextCollisionInSector(sectorX, sectorY, tickTimeRemaining);

                if ((sectorCollision.mTime < earliestSectorCollision.mTime)
                    || ((sectorCollision.mTime == earliestSectorCollision.mTime)
                        && (sectorCollision.mType == CollisionType::BallToBall)
                        && (currentSector < earliestSectorIndex)))
                {
                    earliestSectorCollision = sectorCollision;
                    earliestSectorIndex = currentSector;
                }
            }

            sectorIndex = mNextSector.fetch_add(
                SECTOR_SEARCH_CHUNK_SIZE, std::memory_order_relaxed);
        }

        {
            std::lock_guard<std::mutex> lock(mSectorSearchMutex);
            mWorkerBestCollisions[workerIndex] = earliestSectorCollision;
            mWorkerBestSectorIndices[workerIndex] = earliestSectorIndex;
            ++mCompletedSectorWorkers;
            if (mCompletedSectorWorkers == mSectorWorkers.size())
            {
                mSectorSearchComplete.notify_one();
            }
        }
    }
}

void Engine::BuildSectorMap()
{
    // Empty the sector map
    for (auto& row : mSectorMap)
    {
        for (auto& sector : row)
        {
            sector.clear();
        }
    }

    // Add each ball to every sector it could possibly collide with
    for (const auto& ball : mBalls)
    {
        const int ballXIndex = static_cast<int>(ball.positionX() / SECTOR_SIZE_X);
        const int ballYIndex = static_cast<int>(ball.positionY() / SECTOR_SIZE_Y);

        const int ballXMinIndex = std::max(ballXIndex - 1, 0);
        const int ballYMinIndex = std::max(ballYIndex - 1, 0);

        const int ballXMaxIndex = std::min(ballXIndex + 1, NUMBER_X_SEARCH_SECTORS - 1);
        const int ballYMaxIndex = std::min(ballYIndex + 1, NUMBER_Y_SEARCH_SECTORS - 1);
        
        for (int sectorX = ballXMinIndex; sectorX <= ballXMaxIndex; sectorX++)
        {
            for (int sectorY = ballYMinIndex; sectorY <= ballYMaxIndex; sectorY++)
            {
                mSectorMap[sectorX][sectorY].push_back(ball.index());
            }
        }
    }
}

void Engine::run()
{
    std::chrono::steady_clock::time_point startTime =
        std::chrono::steady_clock::now();

    while (true)
    {
        if (WindowShouldClose())
        {
            break;
        }

        // Apply gravity
        for (Ball& ball : mBalls)
        {
            ball.ApplyGravity();
        }

        double collisionTime = 0;

        // While there are collisions to resolve, resolve them 1 by 1 by:
        // 1) Find time of first collision t1
        // 2) Move all balls for time t1
        // 3) Update velocities for the balls that just collided
        while (collisionTime < TICK_DURATION_S)
        {
            // Build map of all balls that could possibly collide with each sector
            BuildSectorMap();

            const double tickTimeRemaining = TICK_DURATION_S - collisionTime;

            // 1) Find time of first collision t1
            FutureCollision earliestCollision = findNextCollision(tickTimeRemaining);

            // If no collision, run until end of frame
            if (earliestCollision.mType == CollisionType::None)
            {
                earliestCollision.mTime = TICK_DURATION_S - collisionTime;
            }
            collisionTime += earliestCollision.mTime;
            
            // 2) Move all balls for time t1
            for (Ball& ball: mBalls)
            {
                ball.Move(earliestCollision.mTime);
            }

            // 3) Update velocities for the balls that just collided
            if ((earliestCollision.mType == CollisionType::BallToWallX)
                || (earliestCollision.mType == CollisionType::BallToWallY))
            {
                mCollisionCount++;
                mBalls[earliestCollision.mBallIndex1].ApplyWallBounce(earliestCollision.mType);
            }
            else if (earliestCollision.mType == CollisionType::BallToBall)
            {
                mCollisionCount++;
                mBalls[earliestCollision.mBallIndex1].ApplyBallBounce(mBalls[earliestCollision.mBallIndex2]);
            }
        }

        std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();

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
            const Vector2 center{
                static_cast<float>(ball.positionX()),
                static_cast<float>(MAX_Y - ball.positionY())};
            const float radius = static_cast<float>(ball.radius());

            DrawCircle(
                static_cast<int>(center.x),
                static_cast<int>(center.y),
                radius,
                ball.color());
            DrawRing(center, radius - 2.0f, radius, 0.0f, 360.0f, 32, BLACK);
        }

        EndDrawing();

        currentTime = std::chrono::steady_clock::now();
        if (currentTime >= mNextSecond)
        {
            std::cout << "FPS: " << mFrameCount << ", Collisions: " << mCollisionCount << std::endl;
            mFrameCount = 0;
            mCollisionCount = 0;
            mNextSecond += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::seconds(1));
        }
    }
}
