#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include <vector>
#include <string>

class ScoreManager
{
private:
    int m_score;
    int m_lives;
    std::string m_filename;
    std::vector<int> m_highScores;

    static bool compareScoresDesc(int a, int b);

public:
    ScoreManager(const std::string& filename = "wyniki.txt", int startLives = 3);

    void reset(int startLives = 3);
    void addPoints(int points);
    bool loseLife();
    void setScore(int score);
    void setLives(int lives);

    bool loadHighScores();
    bool saveHighScores() const;
    void recordCurrentScore();

    int getScore() const { return m_score; }
    int getLives() const { return m_lives; }
    const std::vector<int>& getHighScores() const { return m_highScores; }
};

#endif