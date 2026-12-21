#include "ScoreManager.h"
#include <fstream>
#include <algorithm>

bool ScoreManager::compareScoresDesc(int a, int b)
{
    return a > b;
}

ScoreManager::ScoreManager(const std::string& filename, int startLives)
    : m_score(0),
      m_lives(startLives > 0 ? startLives : 3),
      m_filename(filename)
{
    loadHighScores();
}

void ScoreManager::reset(int startLives)
{
    m_score = 0;
    m_lives = (startLives > 0) ? startLives : 3;
}

void ScoreManager::addPoints(int points)
{
    if (points > 0)
    {
        m_score += points;
    }
}

bool ScoreManager::loseLife()
{
    if (m_lives > 0)
    {
        m_lives -= 1;
    }
    return m_lives <= 0;
}

void ScoreManager::setScore(int score)
{
    m_score = (score >= 0) ? score : 0;
}

void ScoreManager::setLives(int lives)
{
    m_lives = (lives > 0) ? lives : 1;
}

bool ScoreManager::loadHighScores()
{
    std::ifstream file(m_filename);
    if (!file.is_open())
    {
        return false;
    }

    m_highScores.clear();
    int value = 0;
    while (file >> value)
    {
        if (value >= 0)
        {
            m_highScores.push_back(value);
        }
    }

    std::sort(m_highScores.begin(), m_highScores.end(), compareScoresDesc);
    if (m_highScores.size() > 5)
    {
        m_highScores.resize(5);
    }

    file.close();
    return true;
}

bool ScoreManager::saveHighScores() const
{
    std::ofstream file(m_filename);
    if (!file.is_open())
    {
        return false;
    }

    for (int score : m_highScores)
    {
        file << score << "\n";
    }

    file.close();
    return true;
}

void ScoreManager::recordCurrentScore()
{
    if (m_score <= 0)
    {
        return;
    }

    m_highScores.push_back(m_score);
    std::sort(m_highScores.begin(), m_highScores.end(), compareScoresDesc);
    if (m_highScores.size() > 5)
    {
        m_highScores.resize(5);
    }

    saveHighScores();
}