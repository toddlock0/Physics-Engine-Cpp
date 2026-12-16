#include "Constants.hpp"
#include "Collision.hpp"
#include "Engine.hpp"

#include <iostream>
#include <limits>
#include <raylib.h>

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
}

FutureCollision Engine::findNextCollisionInSector(const int sectorX, const int sectorY, const double tickTimeRemaining) const
{
    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    for (int i = 0; i < mSectorMap[sectorX][sectorY].size(); i++)
    {
        const Ball& ball1 = mBalls[mSectorMap[sectorX][sectorY][i]];
        const int ball1SectorX = static_cast<int>(ball1.positionX() / SECTOR_SIZE_X);
        const int ball1SectorY = static_cast<int>(ball1.positionY() / SECTOR_SIZE_Y);

        for (int p = i + 1; p < mSectorMap[sectorX][sectorY].size(); p++)
        {
            const Ball& ball2 = mBalls[mSectorMap[sectorX][sectorY][p]];
            const int ball2SectorX = static_cast<int>(ball2.positionX() / SECTOR_SIZE_X);
            const int ball2SectorY = static_cast<int>(ball2.positionY() / SECTOR_SIZE_Y);
            const int canonicalSectorX = std::max(std::max(ball1SectorX, ball2SectorX) - 1, 0);
            const int canonicalSectorY = std::max(std::max(ball1SectorY, ball2SectorY) - 1, 0);

            if ((sectorX != canonicalSectorX) || (sectorY != canonicalSectorY))
            {
                continue;
            }

            FutureCollision ballCollision = ball1.FutureCollides(ball2, tickTimeRemaining);
            if (ballCollision.mTime < earliestCollision.mTime)
            {
                earliestCollision = ballCollision;
            }
        }
    }

    return earliestCollision;
}

FutureCollision Engine::findNextCollision(const double tickTimeRemaining) const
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

    // Find earliest collision in each sector
    for (int sectorX = 0; sectorX < NUMBER_X_SEARCH_SECTORS; sectorX++)
    {
        for (int sectorY = 0; sectorY < NUMBER_Y_SEARCH_SECTORS; sectorY++)
        {
            FutureCollision earliestSectorCollision = findNextCollisionInSector(sectorX, sectorY, tickTimeRemaining);
            if (earliestSectorCollision.mTime < earliestCollision.mTime)
            {
                earliestCollision = earliestSectorCollision;
            }
        }
    }

    return earliestCollision;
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

int Engine::FindClosestBallToMouse() const
{
    if (mBalls.empty())
    {
        return -1;
    }

    int closestBallIndex = mBalls.front().index();
    double closestBallDistance = mBalls.front().EuclideanDistance(mMousePosition.x, mMousePosition.y);

    for (const auto& ball : mBalls)
    {
        const double ballDistance = ball.EuclideanDistance(mMousePosition.x, mMousePosition.y);
        if (ballDistance < closestBallDistance)
        {
            closestBallIndex = ball.index();
            closestBallDistance = ballDistance;
        }
    }

    return closestBallIndex;
}

void Engine::PopBusiestSector()
{
    std::cout << "   Popped!" << std::endl;

    // Find the sector with the most balls in it (row 0 and column 0 included,
    // since balls resting on the floor have their centers in row 0)
    int busiestSectorX = 0;
    int busiestSectorY = 0;
    std::size_t mostBalls = 0;

    for (int sectorX = 0; sectorX < NUMBER_X_SEARCH_SECTORS; sectorX++)
    {
        for (int sectorY = 0; sectorY < NUMBER_Y_SEARCH_SECTORS; sectorY++)
        {
            const std::size_t ballsInSector = mSectorMap[sectorX][sectorY].size();
            if (ballsInSector > mostBalls)
            {
                busiestSectorX = sectorX;
                busiestSectorY = sectorY;
                mostBalls = ballsInSector;
            }
        }
    }

    for (Ball& ball : mBalls)
    {
        ball.ApplyPop(busiestSectorX, busiestSectorY);
    }
}

void Engine::CorrectPositions()
{
    // Push overlapping pairs apart. Checks every pair, which is cheap for ~100 balls
    // (about 5000 distance checks per tick); switch to the sector map if NUMBER_BALLS grows a lot.
    for (std::size_t i = 0; i < mBalls.size(); i++)
    {
        for (std::size_t j = i + 1; j < mBalls.size(); j++)
        {
            mBalls[i].SeparateFrom(mBalls[j]);
        }
    }

    // Pushing apart can nudge a ball slightly past a wall, so put it back inside
    for (Ball& ball : mBalls)
    {
        ball.ClampInsideWalls();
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

        mMousePosition = GetMousePosition();
        mMousePosition.y = MAX_Y - mMousePosition.y;

        bool mouseClickedNow = IsMouseButtonDown(MOUSE_BUTTON_LEFT);
        if (mMouseClicked == true && mouseClickedNow == false)
        { 
            std::cout << "Flicking ball " << mBallCurrentlyFlicking
                      << " toward mouse " << mMousePosition.x << ", " << mMousePosition.y << std::endl;;
            mBalls[mBallCurrentlyFlicking].ApplyMouseFlick(mMousePosition.x, mMousePosition.y);
            mBallCurrentlyFlicking = -1;
        }
        else if (mMouseClicked == false && mouseClickedNow == true)
        {
            mBallCurrentlyFlicking = FindClosestBallToMouse();
        }
        mMouseClicked = mouseClickedNow;

        double collisionTime = 0;

        if (mMouseClicked == false)
        {
            // Apply gravity and click spring
            for (Ball& ball : mBalls)
            {
                ball.ApplyGravity();
                if (mMouseClicked)
                {
                    ball.ApplyGravityField(mMousePosition);
                }
            }
        }
        else
        {
            collisionTime = TICK_DURATION_S;
        }

        // While there are collisions to resolve, resolve them 1 by 1 by:
        // 1) Find time of first collision t1
        // 2) Move all balls for time t1
        // 3) Update velocities for the balls that just collided
        int tickCollisionCount = 0;
        while (collisionTime < TICK_DURATION_S)
        {
            // Build map of all balls that could possibly collide within each sector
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
                tickCollisionCount++;
                mBalls[earliestCollision.mBallIndex1].ApplyWallBounce(earliestCollision.mType);
            }
            else if (earliestCollision.mType == CollisionType::BallToBall)
            {
                mCollisionCount++;
                tickCollisionCount++;
                mBalls[earliestCollision.mBallIndex1].ApplyBallBounce(mBalls[earliestCollision.mBallIndex2]);
            }

            // Too many collisions in this tick: pop right away to break up the jam,
            // then start counting again in case it is still stuck
            if (tickCollisionCount > POP_COLLISION_COUNT)
            {
                PopBusiestSector();
                tickCollisionCount = 0;
            }
        }

        // Remove any small overlaps left over from slow contacts
        CorrectPositions();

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
        ClearBackground(YELLOW);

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

            const double angle = ball.angle();
            const double dx = ball.radius() * std::cos(angle);
            const double dy = ball.radius() * std::sin(angle);

            const Vector2 start{
                static_cast<float>(ball.positionX() - dx),
                static_cast<float>(MAX_Y - (ball.positionY() - dy))
            };
            const Vector2 end{
                static_cast<float>(ball.positionX() + dx),
                static_cast<float>(MAX_Y - (ball.positionY() + dy))
            };

            DrawLineEx(start, end, 2.0f, BLACK);

            Color borderColor = ball.index() == mBallCurrentlyFlicking ? WHITE : BLACK;
            float borderWidth = ball.index() == mBallCurrentlyFlicking ? 3.0f : 2.0f;

            DrawRing(center, radius - borderWidth, radius + borderWidth, 0.0f, 360.0f, 32, borderColor);
        }

        if (mMouseClicked)
        {
            const Vector2 center{
                static_cast<float>(mBalls[mBallCurrentlyFlicking].positionX()),
                static_cast<float>(MAX_Y - mBalls[mBallCurrentlyFlicking].positionY())};
            const Vector2 mouseScreen{
                static_cast<float>(mMousePosition.x),
                static_cast<float>(MAX_Y - mMousePosition.y)
            };
            DrawLineEx(center, mouseScreen, 4.0f, WHITE);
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
