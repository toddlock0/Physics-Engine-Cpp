#pragma once

#include "Collision.hpp"

class Ball
{
public:
    explicit Ball(int index);
    Ball(int index, double positionX, double positionY, double velocityX,
         double velocityY, double radius);

    void Move(double time);
    void ApplyGravity();
    void ApplyWallBounce(CollisionType collisionType);
    void ApplyBallBounce(Ball& other);


    bool SimpleCollides(const Ball& other) const;
    FutureCollision FutureCollides(const Ball& other, const double tickTimeRemaining) const;
    FutureCollision WallCollides(const double tickTimeRemaining) const;

    double positionX() const;
    double positionY() const;
    double velocityX() const;
    double velocityY() const;
    double radius() const;

private:
    int mIndex;
    double mPositionX;
    double mPositionY;
    double mVelocityX;
    double mVelocityY;
    double mRadius;
};
