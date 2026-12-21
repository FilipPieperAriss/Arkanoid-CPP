#include "Hud.h"
#include <sstream>

Hud::Hud(const sf::Font& font)
    : m_text(font, "", 20)
{
    m_text.setFillColor(sf::Color::White);
    m_text.setPosition({15.f, 10.f});
}

void Hud::update(int score, int lives, int level, int maxLevels)
{
    std::ostringstream oss;
    oss << "Punkty: " << score
        << "   |   Zycia: " << lives
        << "   |   Poziom: " << level << "/" << maxLevels
        << "   |   [P] Pauza";
    m_text.setString(oss.str());
}

void Hud::draw(sf::RenderTarget& target) const
{
    target.draw(m_text);
}