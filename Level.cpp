#include "Level.h"
#include <algorithm>
#include <cstddef>

Level::Level(float worldWidth, int maxLevels)
    : m_worldWidth(worldWidth > 0.f ? worldWidth : 800.f),
      m_currentLevel(1),
      m_maxLevels(maxLevels > 0 ? maxLevels : 2),
      m_blockSize({120.f, 25.f})
{
    load(1);
}

void Level::setCurrentLevel(int level)
{
    if (level < 1) { level = 1; }
    if (level > m_maxLevels) { level = m_maxLevels; }
    m_currentLevel = level;
}

void Level::load(int levelNumber)
{
    setCurrentLevel(levelNumber);

    const int cols = 6;
    const int rows = (m_currentLevel == 1) ? 5 : 6;
    const float gap = 4.f;
    const float marginX = 12.f;
    const float topOffset = 55.f;
    const float blockHeight = 25.f;

    float availableWidth = m_worldWidth - 2.f * marginX - (cols - 1) * gap;
    float blockWidth = availableWidth / static_cast<float>(cols);
    m_blockSize = {blockWidth, blockHeight};

    m_stones.clear();
    m_stones.reserve(static_cast<std::size_t>(rows * cols));

    for (int row = 0; row < rows; ++row)
    {
        for (int col = 0; col < cols; ++col)
        {
            if (m_currentLevel == 2 && (row + col) % 2 == 1 && row >= 2)
            {
                continue;
            }

            float posX = marginX + static_cast<float>(col) * (blockWidth + gap);
            float posY = topOffset + static_cast<float>(row) * (blockHeight + gap);
            int hp = (row == 0) ? 3 : ((row <= 2) ? 2 : 1);

            m_stones.emplace_back(sf::Vector2f(posX, posY), m_blockSize, hp);
        }
    }
}

int Level::resolveCollision(Ball& ball, const CollisionManager& collisions)
{
    int earnedPoints = collisions.resolveBallStones(ball, m_stones);
    if (earnedPoints > 0)
    {
        removeDestroyed();
    }
    return earnedPoints;
}

void Level::removeDestroyed()
{
    m_stones.erase(
        std::remove_if(m_stones.begin(), m_stones.end(), Stone::isDestroyedCheck),
        m_stones.end()
    );
}

void Level::draw(sf::RenderTarget& target) const
{
    for (const auto& stone : m_stones)
    {
        stone.render(target);
    }
}