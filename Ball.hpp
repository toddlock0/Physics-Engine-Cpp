#pragma once

#include "Collision.hpp"

class Ball
{
public:
    explicit Ball(int index);
    Ball(int index, float positionX, float positionY, float velocityX,
         float velocityY, float radius);

    void Move();
    void ApplyGravity();


    bool SimpleCollides(const Ball& other) const;
    FutureCollision FutureCollides(const Ball& other) const;
    FutureCollision WallCollides(const Ball& other) const;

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
