#include "Constants.hpp"
#include "Ball.hpp"

Ball::Ball(int index)
    : mIndex(index),
      mPositionX(static_cast<float>(Utility::RandomDouble(MIN_X + BALL_MAX_RADIUS, MAX_X - BALL_MAX_RADIUS))),
      mPositionY(static_cast<float>(Utility::RandomDouble(MIN_Y + BALL_MAX_RADIUS, MAX_Y - BALL_MAX_RADIUS))),
      mVelocityX(static_cast<float>(
          Utility::RandomDouble(-BALL_START_MAX_SPEED, BALL_START_MAX_SPEED))),
      mVelocityY(static_cast<float>(
          Utility::RandomDouble(-BALL_START_MAX_SPEED, BALL_START_MAX_SPEED))),
      mRadius(static_cast<float>(
          Utility::RandomDouble(BALL_MIN_RADIUS, BALL_MAX_RADIUS)))
{
}

Ball::Ball(int index, float positionX, float positionY, float velocityX,
           float velocityY, float radius)
    : mIndex(index),
      mPositionX(positionX),
      mPositionY(positionY),
      mVelocityX(velocityX),
      mVelocityY(velocityY),
      mRadius(radius)
{
}

bool Ball::SimpleCollides(const Ball& other) const
{
    float dx = mPositionX - other.mPositionX;
    float dy = mPositionY - other.mPositionY;
    float distanceSquared = dx * dx + dy * dy;
    float radiusSum = mRadius + other.mRadius;
    return distanceSquared <= radiusSum * radiusSum;
}

FutureCollision Ball::FutureCollides(const Ball& other) const
{
    // Placeholder for future collision detection logic
    return FutureCollision(-1.0, CollisionType::BallToBall, -1, -1); // No future collision
}

FutureCollision Ball::WallCollides(const Ball& other) const
{
    // Placeholder for future collision detection logic
    return FutureCollision(-1.0, CollisionType::BallToWall, -1, -1); // No future collision
}