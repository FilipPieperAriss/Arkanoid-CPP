#include "GameState.h"
#include <iostream>
#include <fstream>

GameState::GameState()
    : m_paddlePosition({0.f, 0.f}),
      m_ballPosition({0.f, 0.f}),
      m_ballVelocity({0.f, 0.f}),
      m_score(0),
      m_lives(3),
      m_level(1)
{
}

void GameState::capture(const Paddle& paddle, const Ball& ball,
                        const std::vector<Stone>& stones,
                        int score, int lives, int level)
{
    m_paddlePosition = paddle.getPosition();
    m_ballPosition = ball.getPosition();
    m_ballVelocity = ball.getVelocity();
    m_score = score;
    m_lives = lives;
    m_level = level;

    m_blocks.clear();
    for (const auto& stone : stones)
    {
        if (!stone.isDestroyed())
        {
            m_blocks.push_back({stone.getPosition().x, stone.getPosition().y, stone.getHP()});
        }
    }
}

void GameState::print() const
{
    std::cout << "Paletka: x=" << m_paddlePosition.x << " y=" << m_paddlePosition.y << "\n";
    std::cout << "Pilka: x=" << m_ballPosition.x << " y=" << m_ballPosition.y
              << " vx=" << m_ballVelocity.x << " vy=" << m_ballVelocity.y << "\n";
    std::cout << "Wynik: " << m_score << " Zycia: " << m_lives << " Poziom: " << m_level << "\n";
    std::cout << "Bloki: " << m_blocks.size() << "\n";
}

bool GameState::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    file << "PADDLE " << m_paddlePosition.x << " " << m_paddlePosition.y << "\n";
    file << "BALL " << m_ballPosition.x << " " << m_ballPosition.y << " "
         << m_ballVelocity.x << " " << m_ballVelocity.y << "\n";
    file << "STATS " << m_score << " " << m_lives << " " << m_level << "\n";
    file << "BLOCKS_COUNT " << m_blocks.size() << "\n";

    for (const auto& block : m_blocks)
    {
        file << block.x << " " << block.y << " " << block.hp << "\n";
    }

    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string label;
    if (!(file >> label >> m_paddlePosition.x >> m_paddlePosition.y) || label != "PADDLE")
    {
        return false;
    }

    if (!(file >> label >> m_ballPosition.x >> m_ballPosition.y
               >> m_ballVelocity.x >> m_ballVelocity.y) || label != "BALL")
    {
        return false;
    }

    if (!(file >> label >> m_score >> m_lives >> m_level) || label != "STATS")
    {
        return false;
    }

    int blocksCount = 0;
    if (!(file >> label >> blocksCount) || label != "BLOCKS_COUNT" || blocksCount < 0)
    {
        return false;
    }

    m_blocks.clear();
    m_blocks.reserve(static_cast<std::size_t>(blocksCount));
    for (int i = 0; i < blocksCount; ++i)
    {
        BlockData data{0.f, 0.f, 1};
        if (!(file >> data.x >> data.y >> data.hp))
        {
            return false;
        }
        m_blocks.push_back(data);
    }

    file.close();
    return true;
}

void GameState::apply(Paddle& paddle, Ball& ball,
                      std::vector<Stone>& stones,
                      const sf::Vector2f& blockSize,
                      int& score, int& lives, int& level) const
{
    paddle.setPosition(m_paddlePosition);
    ball.reset(m_ballPosition, m_ballVelocity);
    score = m_score;
    lives = m_lives;
    level = m_level;

    stones.clear();
    stones.reserve(m_blocks.size());
    for (const auto& data : m_blocks)
    {
        stones.emplace_back(sf::Vector2f(data.x, data.y), blockSize, data.hp);
    }
}