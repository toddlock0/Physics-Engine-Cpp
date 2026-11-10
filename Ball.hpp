#pragma once

#include "Collision.hpp"

class Ball
{
public:
    explicit Ball(int index);
    Ball(int index, float positionX, float positionY, float velocityX,
         float velocityY, float radius);

    void Move(double time);
    void ApplyGravity();
    void ApplyWallBounce(CollisionType collisionType);
    void ApplyBallBounce(Ball& other);


    bool SimpleCollides(const Ball& other) const;
    FutureCollision FutureCollides(const Ball& other, double tickTimeRemaining) const;
    FutureCollision WallCollides(double tickTimeRemaining) const;

    float positionX() const;
    float positionY() const;
    float velocityX() const;
    float velocityY() const;
    float radius() const;

private:
    int mIndex;
    float mPositionX;
    float mPositionY;
    float mVelocityX;
    float mVelocityY;
    float mRadius;
};
