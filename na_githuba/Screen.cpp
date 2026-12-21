#include "Screen.h"

Screen::Screen(float windowWidth)
    : m_windowWidth(windowWidth > 0.f ? windowWidth : 800.f)
{
}

void Screen::centerText(sf::Text& text, float windowWidth, float y)
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y});
    text.setPosition({windowWidth / 2.f, y});
}