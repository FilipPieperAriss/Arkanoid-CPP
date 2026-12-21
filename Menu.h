#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Menu
{
private:
    int m_selectedIndex;
    std::vector<sf::Text> m_items;

    void updateColors();

public:
    Menu(const sf::Font& font,
         const std::vector<std::string>& labels,
         float windowWidth,
         float startY,
         float spacing);

    void moveUp();
    void moveDown();
    void resetSelection();
    void draw(sf::RenderTarget& target) const;

    int getSelectedItem() const { return m_selectedIndex; }
};

#endif