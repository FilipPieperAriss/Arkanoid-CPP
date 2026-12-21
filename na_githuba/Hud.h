#ifndef HUD_H
#define HUD_H

#include <SFML/Graphics.hpp>

class Hud
{
private:
    sf::Text m_text;

public:
    explicit Hud(const sf::Font& font);

    void update(int score, int lives, int level, int maxLevels);
    void draw(sf::RenderTarget& target) const;
};

#endif