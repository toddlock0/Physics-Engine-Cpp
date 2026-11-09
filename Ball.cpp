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

void Ball::Move(double time)
{
    mPositionX += mVelocityX * time;
    mPositionY += mVelocityY * time;
}

void Ball::ApplyGravity()
{
    mVelocityY += GRAVITY_ACCELERATION / FRAMES_PER_SECOND;
}

void Ball::ApplyWallBounce(CollisionType collisionType)
{
    if (collisionType == CollisionType::BallToWallX)
    {
        mVelocityX *= -0.8f;
    }
    else if (collisionType == CollisionType::BallToWallY)
    {
        mVelocityY *= -0.8f;
    }
}

bool Ball::SimpleCollides(const Ball& other) const
{
    float dx = mPositionX - other.mPositionX;
    float dy = mPositionY - other.mPositionY;
    float distanceSquared = dx * dx + dy * dy;
    float radiusSum = mRadius + other.mRadius;
    return distanceSquared <= radiusSum * radiusSum;
}

FutureCollision Ball::FutureCollides(const Ball& other, double collisionTimeNs) const
{
    // Placeholder for future collision detection logic
    return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
}

FutureCollision Ball::WallCollides(double tickTimeRemaining) const
{
    float dx = mVelocityX * tickTimeRemaining;
    float dy = mVelocityY * tickTimeRemaining;
    float newPositionX = mPositionX + dx;
    float newPositionY = mPositionY + dy;

    FutureCollision earliestCollision = FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);

    if (newPositionX - mRadius < MIN_X)
    {
        float collisionTime = (MIN_X + mRadius - mPositionX) / mVelocityX;
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallX, mIndex, -1);
        }
    }
    if (newPositionX + mRadius > MAX_X)
    {
        float collisionTime = (MAX_X - mPositionX - mRadius) / mVelocityX;
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallX, mIndex, -1);
        }
    }
    if (newPositionY - mRadius < MIN_Y)
    {
        float collisionTime = (MIN_Y + mRadius - mPositionY) / mVelocityY;
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallY, mIndex, -1);
        }
    }
    if (newPositionY + mRadius > MAX_Y)
    {
        float collisionTime = (MAX_Y - mPositionY - mRadius) / mVelocityY;
        if ((0 <= collisionTime) && (collisionTime <= tickTimeRemaining) && (collisionTime < earliestCollision.mTime))
        {
            earliestCollision = FutureCollision(collisionTime, CollisionType::BallToWallY, mIndex, -1);
        }
    }
    return earliestCollision;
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