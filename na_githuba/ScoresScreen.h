#ifndef SCORESSCREEN_H
#define SCORESSCREEN_H

#include <vector>
#include "Screen.h"

class ScoresScreen : public Screen
{
private:
    const sf::Font& m_font;
    sf::Text m_title;
    sf::Text m_hintText;
    std::vector<sf::Text> m_lines;

public:
    ScoresScreen(const sf::Font& font, float windowWidth);

    void setScores(const std::vector<int>& scores);
    void draw(sf::RenderTarget& target) const override;
};

#endif