#ifndef LEVEL_H
#define LEVEL_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Stone.h"
#include "Ball.h"
#include "CollisionManager.h"

class Level
{
private:
    float m_worldWidth;
    int m_currentLevel;
    int m_maxLevels;
    sf::Vector2f m_blockSize;
    std::vector<Stone> m_stones;

    void removeDestroyed();

public:
    Level(float worldWidth, int maxLevels = 2);

    void load(int levelNumber);
    int resolveCollision(Ball& ball, const CollisionManager& collisions);
    void draw(sf::RenderTarget& target) const;

    bool isCleared() const { return m_stones.empty(); }
    bool hasNextLevel() const { return m_currentLevel < m_maxLevels; }
    int getCurrentLevel() const { return m_currentLevel; }
    int getMaxLevels() const { return m_maxLevels; }
    void setCurrentLevel(int level);
    sf::Vector2f getBlockSize() const { return m_blockSize; }

    std::vector<Stone>& getStones() { return m_stones; }
    const std::vector<Stone>& getStones() const { return m_stones; }
};

#endif