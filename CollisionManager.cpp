#include "CollisionManager.h"
#include <algorithm>
#include <cmath>

CollisionManager::CollisionManager(float worldWidth, float worldHeight)
    : m_worldWidth(worldWidth > 0.f ? worldWidth : 800.f),
      m_worldHeight(worldHeight > 0.f ? worldHeight : 600.f)
{
}

bool CollisionManager::clampPaddleToBounds(Paddle& paddle) const
{
    sf::Vector2f pos = paddle.getPosition();
    float halfWidth = paddle.getSize().x / 2.f;
    bool clamped = false;

    if (pos.x - halfWidth < 0.f)
    {
        pos.x = halfWidth;
        clamped = true;
    }
    if (pos.x + halfWidth > m_worldWidth)
    {
        pos.x = m_worldWidth - halfWidth;
        clamped = true;
    }

    if (clamped)
    {
        paddle.setPosition(pos);
    }
    return clamped;
}

bool CollisionManager::resolveBallWalls(Ball& ball) const
{
    sf::Vector2f pos = ball.getPosition();
    sf::Vector2f vel = ball.getVelocity();
    float r = ball.getRadius();
    bool bounced = false;

    if (pos.x - r <= 0.f)
    {
        pos.x = r;
        ball.setPosition(pos);
        if (vel.x < 0.f)
        {
            ball.bounceX();
        }
        bounced = true;
    }
    else if (pos.x + r >= m_worldWidth)
    {
        pos.x = m_worldWidth - r;
        ball.setPosition(pos);
        if (vel.x > 0.f)
        {
            ball.bounceX();
        }
        bounced = true;
    }

    if (pos.y - r <= 0.f)
    {
        pos.y = r;
        ball.setPosition(pos);
        if (vel.y < 0.f)
        {
            ball.bounceY();
        }
        bounced = true;
    }

    return bounced;
}

bool CollisionManager::isBallBelowBottom(const Ball& ball) const
{
    return (ball.getPosition().y - ball.getRadius()) > m_worldHeight;
}

bool CollisionManager::resolveBallPaddle(Ball& ball, const Paddle& paddle) const
{
    sf::Vector2f bPos = ball.getPosition();
    sf::Vector2f bVel = ball.getVelocity();
    float r = ball.getRadius();

    sf::Vector2f pPos = paddle.getPosition();
    sf::Vector2f pSize = paddle.getSize();

    float palLeft = pPos.x - pSize.x / 2.f;
    float palRight = pPos.x + pSize.x / 2.f;
    float palTop = pPos.y - pSize.y / 2.f;

    if (bVel.y > 0.f &&
        bPos.x + r >= palLeft && bPos.x - r <= palRight &&
        bPos.y + r >= palTop && bPos.y - r < palTop)
    {
        float relativeOffset = (bPos.x - pPos.x) / (pSize.x / 2.f);
        relativeOffset = std::clamp(relativeOffset, -1.f, 1.f);

        float newVx = relativeOffset * 280.f;
        float newVy = -std::abs(bVel.y);

        ball.setVelocity({newVx, newVy});
        ball.setPosition({bPos.x, palTop - r - 0.5f});
        return true;
    }

    return false;
}

int CollisionManager::resolveBallStones(Ball& ball, std::vector<Stone>& stones) const
{
    sf::Vector2f bPos = ball.getPosition();
    float r = ball.getRadius();

    for (auto& stone : stones)
    {
        if (stone.isDestroyed())
        {
            continue;
        }

        sf::Vector2f sPos = stone.getPosition();
        sf::Vector2f sSize = stone.getSize();

        if (bPos.x + r >= sPos.x && bPos.x - r <= sPos.x + sSize.x &&
            bPos.y + r >= sPos.y && bPos.y - r <= sPos.y + sSize.y)
        {
            float overlapLeft = (bPos.x + r) - sPos.x;
            float overlapRight = (sPos.x + sSize.x) - (bPos.x - r);
            float overlapTop = (bPos.y + r) - sPos.y;
            float overlapBottom = (sPos.y + sSize.y) - (bPos.y - r);

            float minOverlapX = std::min(overlapLeft, overlapRight);
            float minOverlapY = std::min(overlapTop, overlapBottom);

            if (minOverlapX < minOverlapY)
            {
                ball.bounceX();
                if (overlapLeft < overlapRight)
                {
                    ball.setPosition({sPos.x - r - 0.5f, bPos.y});
                }
                else
                {
                    ball.setPosition({sPos.x + sSize.x + r + 0.5f, bPos.y});
                }
            }
            else
            {
                ball.bounceY();
                if (overlapTop < overlapBottom)
                {
                    ball.setPosition({bPos.x, sPos.y - r - 0.5f});
                }
                else
                {
                    ball.setPosition({bPos.x, sPos.y + sSize.y + r + 0.5f});
                }
            }

            bool destroyedNow = stone.hit();
            return destroyedNow ? 30 : 10;
        }
    }

    return 0;
}