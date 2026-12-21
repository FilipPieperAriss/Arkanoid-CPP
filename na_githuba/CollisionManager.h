#ifndef COLLISIONMANAGER_H
#define COLLISIONMANAGER_H

#include <vector>
#include "Paddle.h"
#include "Ball.h"
#include "Stone.h"

class CollisionManager
{
private:
    float m_worldWidth;
    float m_worldHeight;

public:
    CollisionManager(float worldWidth, float worldHeight);

    bool clampPaddleToBounds(Paddle& paddle) const;
    bool resolveBallWalls(Ball& ball) const;
    bool isBallBelowBottom(const Ball& ball) const;
    bool resolveBallPaddle(Ball& ball, const Paddle& paddle) const;
    int resolveBallStones(Ball& ball, std::vector<Stone>& stones) const;
};

#endif