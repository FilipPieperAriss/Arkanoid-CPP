#ifndef MENUSCREEN_H
#define MENUSCREEN_H

#include <vector>
#include <string>
#include "Screen.h"
#include "Menu.h"

class MenuScreen : public Screen
{
private:
    bool m_hasOverlay;
    sf::RectangleShape m_overlay;
    sf::Text m_title;
    Menu m_menu;
    sf::Text m_hintText;
    sf::Text m_statusText;

public:
    MenuScreen(const sf::Font& font,
               const std::string& title,
               const std::vector<std::string>& labels,
               const std::string& hint,
               float windowWidth,
               float windowHeight,
               bool hasOverlay);

    int handleKey(sf::Keyboard::Scancode key);
    void resetSelection();
    void setStatusMessage(const std::string& message);
    void draw(sf::RenderTarget& target) const override;
};

#endif