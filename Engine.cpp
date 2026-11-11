#include "Constants.hpp"
#include "Collision.hpp"
#include "Engine.hpp"

#include <iostream>
#include <limits>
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
            index++;
        }
    }
}

FutureCollision Engine::findNextWallCollision(const double tickTimeRemaining) const
{
    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    for (const auto& ball : mBalls)
    {
        FutureCollision collision = ball.WallCollides(tickTimeRemaining);
        if (collision.mTime < earliestCollision.mTime)
        {
            earliestCollision = collision;
        }
    }

    return earliestCollision;
}

FutureCollision Engine::findNextBallCollision(const double tickTimeRemaining) const
{
    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    for (int i = 0; i < mBalls.size(); i++)
    {
        for (int p = i; p < mBalls.size(); p++)
        {
            FutureCollision collision = mBalls[i].FutureCollides(mBalls[p], tickTimeRemaining);
            if (collision.mTime < earliestCollision.mTime)
            {
                earliestCollision = collision;
            }
        }
    }

    return earliestCollision;
}

FutureCollision Engine::findNextCollision(const double tickTimeRemaining) const
{
    FutureCollision nextWallCollision = findNextWallCollision(tickTimeRemaining);
    FutureCollision nextBallCollision = findNextBallCollision(tickTimeRemaining);
    return nextWallCollision.mTime < nextBallCollision.mTime ? nextWallCollision : nextBallCollision;
}

void Engine::run()
{
    initializeBalls();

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
                mBalls[earliestCollision.mBallIndex1].ApplyWallBounce(earliestCollision.mType);
            }
            else if (earliestCollision.mType == CollisionType::BallToBall)
            {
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
            std::cout << "FPS: " << mFrameCount << std::endl;
            mFrameCount = 0;
            mNextSecond += std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::seconds(1));
        }
    }
}
