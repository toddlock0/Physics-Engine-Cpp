#pragma once

enum CollisionType
{
    BallToBall,
    BallToWallX,
    BallToWallY,
    None
};

struct FutureCollision
{
    FutureCollision(double mTime, CollisionType mType, int mBallIndex1, int mBallIndex2)
        : mTime(mTime), mType(mType), mBallIndex1(mBallIndex1), mBallIndex2(mBallIndex2) {}

    double mTime;
    CollisionType mType;
    int mBallIndex1;
    int mBallIndex2;
};