#pragma once

enum CollisionType
{
    BallToBall,
    BallToWall,
    None
};

struct Collision
{
    Collision(double mTime, int mBallIndex1, int mBallIndex2)
        : mTime(mTime), mBallIndex1(mBallIndex1), mBallIndex2(mBallIndex2) {}

    double mTime;
    CollisionType mType;
    int mBallIndex1;
    int mBallIndex2;
};