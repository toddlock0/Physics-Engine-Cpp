#include "Constants.hpp"
#include "Ball.hpp"

Ball::Ball(int index)
    : mIndex(index),
      mPositionX(Utility::RandomFloat(MIN_X + BALL_MAX_RADIUS, MAX_X - BALL_MAX_RADIUS)),
      mPositionY(Utility::RandomFloat(MIN_Y + BALL_MAX_RADIUS, MAX_Y - BALL_MAX_RADIUS)),
      mVelocityX(Utility::RandomFloat(-BALL_START_MAX_SPEED, BALL_START_MAX_SPEED)),
      mVelocityY(Utility::RandomFloat(-BALL_START_MAX_SPEED, BALL_START_MAX_SPEED)),
      mRadius(Utility::RandomFloat(BALL_MIN_RADIUS, BALL_MAX_RADIUS))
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

void Ball::Move()
{
    mPositionX += mVelocityX / FRAMES_PER_SECOND;
    mPositionY += mVelocityY / FRAMES_PER_SECOND;
}

void Ball::ApplyGravity()
{
    mVelocityY -= GRAVITY_ACCELERATION / FRAMES_PER_SECOND;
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
    return FutureCollision(-1.0, CollisionType::BallToWall, -1, -1); // No wall collision
}

float Ball::positionX() const
{
    return mPositionX;
}

float Ball::positionY() const
{
    return mPositionY;
}

float Ball::velocityX() const
{
    return mVelocityX;
}

float Ball::velocityY() const
{
    return mVelocityY;
}

float Ball::radius() const
{
    return mRadius;
}