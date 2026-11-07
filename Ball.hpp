#pragma once

class Ball
{
public:
    Ball(float mPositionX, float mPositionY, float mVelocityX, float mVelocityY, float mRadius);
private:
    float mPositionX;
    float mPositionY;
    float mVelocityX;
    float mVelocityY;
    float mRadius;
};
