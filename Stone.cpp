#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color(220, 70, 70),
    sf::Color(240, 190, 50),
    sf::Color(65, 145, 235)
};

Stone::Stone(const sf::Vector2f& startPos, const sf::Vector2f& size, int hp)
    : m_hp(hp),
      m_isDestroyed(false)
{
    if (m_hp <= 0)
    {
        m_hp = 1;
    }
    if (m_hp > 3)
    {
        m_hp = 3;
    }

    setPosition(startPos);
    setSize(size);
    setOutlineThickness(2.f);
    setOutlineColor(sf::Color(20, 25, 35));
    updateColor();
}

bool Stone::hit()
{
    if (m_isDestroyed)
    {
        return false;
    }

    m_hp -= 1;
    updateColor();

    if (m_hp <= 0)
    {
        m_isDestroyed = true;
        return true;
    }

    return false;
}

void Stone::updateColor()
{
    if (m_hp >= 0 && m_hp < static_cast<int>(m_colorLUT.size()))
    {
        setFillColor(m_colorLUT.at(static_cast<std::size_t>(m_hp)));
    }
}

void Stone::render(sf::RenderTarget& target) const
{
    if (!m_isDestroyed)
    {
        target.draw(*this);
    }
}

bool Stone::isDestroyedCheck(const Stone& stone)
{
    return stone.isDestroyed();
}