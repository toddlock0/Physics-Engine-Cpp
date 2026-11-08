#pragma once

enum CollisionType
{
    BallToBall,
    BallToWall,
    None
};

struct SimpleCollision
{
    SimpleCollision(CollisionType type, int ballIndex1, int ballIndex2)
        : mType(type), mBallIndex1(ballIndex1), mBallIndex2(ballIndex2) {}

    CollisionType mType;
    int mBallIndex1;
    int mBallIndex2;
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