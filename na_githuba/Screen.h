#ifndef SCREEN_H
#define SCREEN_H

#include <SFML/Graphics.hpp>

class Screen
{
private:
    float m_windowWidth;

protected:
    float getWindowWidth() const { return m_windowWidth; }
    static void centerText(sf::Text& text, float windowWidth, float y);

public:
    explicit Screen(float windowWidth);
    virtual ~Screen() = default;

    virtual void draw(sf::RenderTarget& target) const = 0;
};

#endif