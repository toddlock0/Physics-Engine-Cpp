#include "Constants.hpp"
#include "Ball.hpp"

#include <cmath>
#include <limits>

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

void Ball::ApplyBallBounce(Ball& other)
{
    const double positionDifferenceX = mPositionX - other.mPositionX;
    const double positionDifferenceY = mPositionY - other.mPositionY;
    const double distance = std::hypot(positionDifferenceX, positionDifferenceY);
    if (distance == 0.0)
    {
        return;
    }

    const double relativeVelocityX = mVelocityX - other.mVelocityX;
    const double relativeVelocityY = mVelocityY - other.mVelocityY;
    const double velocityComponentPerpendicularToTangent =
        (relativeVelocityX * positionDifferenceX
         + relativeVelocityY * positionDifferenceY) / distance;
    const double normalizedPositionDifferenceX = positionDifferenceX / distance;
    const double normalizedPositionDifferenceY = positionDifferenceY / distance;
    const double velocityChangeX =
        velocityComponentPerpendicularToTangent * normalizedPositionDifferenceX;
    const double velocityChangeY =
        velocityComponentPerpendicularToTangent * normalizedPositionDifferenceY;

    mVelocityX -= static_cast<float>(velocityChangeX);
    mVelocityY -= static_cast<float>(velocityChangeY);
    other.mVelocityX += static_cast<float>(velocityChangeX);
    other.mVelocityY += static_cast<float>(velocityChangeY);
}

bool Ball::SimpleCollides(const Ball& other) const
{
    float dx = mPositionX - other.mPositionX;
    float dy = mPositionY - other.mPositionY;
    float distanceSquared = dx * dx + dy * dy;
    float radiusSum = mRadius + other.mRadius;
    return distanceSquared <= radiusSum * radiusSum;
}

FutureCollision Ball::FutureCollides(const Ball& other, double tickTimeRemaining) const
{
    const double relativePositionX = mPositionX - other.mPositionX;
    const double relativePositionY = mPositionY - other.mPositionY;
    const double relativeVelocityX = mVelocityX - other.mVelocityX;
    const double relativeVelocityY = mVelocityY - other.mVelocityY;
    const double combinedRadii = mRadius + other.mRadius;

    const double a = relativeVelocityX * relativeVelocityX
        + relativeVelocityY * relativeVelocityY;
    if (a == 0.0)
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    const double b = 2.0 * (relativePositionX * relativeVelocityX
                            + relativePositionY * relativeVelocityY);
    const double c = relativePositionX * relativePositionX
                     + relativePositionY * relativePositionY
                     - combinedRadii * combinedRadii;
    const double discriminant = b * b - 4.0 * a * c;
    if (discriminant < 0.0)
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    const double collisionTime = (-b - std::sqrt(discriminant)) / (2.0 * a);
    if ((collisionTime < 0.0) || (collisionTime > tickTimeRemaining))
    {
        return FutureCollision(std::numeric_limits<double>::max(), CollisionType::None, -1, -1);
    }

    return FutureCollision(collisionTime, CollisionType::BallToBall, mIndex, other.mIndex);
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