#ifndef ENDSCREEN_H
#define ENDSCREEN_H

#include "Screen.h"

class EndScreen : public Screen
{
private:
    sf::Text m_title;
    sf::Text m_scoreText;
    sf::Text m_hintText;

public:
    EndScreen(const sf::Font& font, float windowWidth);

    void configure(bool victory, int score);
    void draw(sf::RenderTarget& target) const override;
};

#endif