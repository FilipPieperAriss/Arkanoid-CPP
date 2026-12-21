#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Paddle.h"
#include "Ball.h"
#include "Stone.h"

struct BlockData
{
    float x;
    float y;
    int hp;
};

class GameState
{
private:
    sf::Vector2f m_paddlePosition;
    sf::Vector2f m_ballPosition;
    sf::Vector2f m_ballVelocity;
    int m_score;
    int m_lives;
    int m_level;
    std::vector<BlockData> m_blocks;

public:
    GameState();

    void capture(const Paddle& paddle, const Ball& ball,
                 const std::vector<Stone>& stones,
                 int score, int lives, int level);
    void print() const;
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Paddle& paddle, Ball& ball,
               std::vector<Stone>& stones,
               const sf::Vector2f& blockSize,
               int& score, int& lives, int& level) const;

    int getScore() const { return m_score; }
    int getLives() const { return m_lives; }
    int getLevel() const { return m_level; }
    std::size_t getBlocksCount() const { return m_blocks.size(); }
};

#endif