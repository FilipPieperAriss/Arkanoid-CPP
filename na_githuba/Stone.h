#ifndef STONE_H
#define STONE_H

#include <SFML/Graphics.hpp>
#include <array>

class Stone : public sf::RectangleShape
{
private:
    int m_hp;
    bool m_isDestroyed;
    static const std::array<sf::Color, 4> m_colorLUT;

public:
    Stone(const sf::Vector2f& startPos, const sf::Vector2f& size, int hp);

    bool hit();
    void updateColor();
    bool isDestroyed() const { return m_isDestroyed; }
    int getHP() const { return m_hp; }
    void render(sf::RenderTarget& target) const;

    static bool isDestroyedCheck(const Stone& stone);
};

#endif