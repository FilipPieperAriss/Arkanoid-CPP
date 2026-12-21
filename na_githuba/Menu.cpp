#include "Menu.h"

Menu::Menu(const sf::Font& font,
           const std::vector<std::string>& labels,
           float windowWidth,
           float startY,
           float spacing)
    : m_selectedIndex(0)
{
    m_items.reserve(labels.size());

    for (std::size_t i = 0; i < labels.size(); ++i)
    {
        m_items.emplace_back(font, labels[i], 34);
        sf::Text& item = m_items.back();
        sf::FloatRect bounds = item.getLocalBounds();
        item.setOrigin({bounds.position.x + bounds.size.x / 2.f, bounds.position.y});
        item.setPosition({windowWidth / 2.f, startY + static_cast<float>(i) * spacing});
    }

    updateColors();
}

void Menu::updateColors()
{
    for (std::size_t i = 0; i < m_items.size(); ++i)
    {
        if (static_cast<int>(i) == m_selectedIndex)
        {
            m_items[i].setFillColor(sf::Color(255, 100, 90));
        }
        else
        {
            m_items[i].setFillColor(sf::Color::White);
        }
    }
}

void Menu::moveUp()
{
    if (m_items.empty())
    {
        return;
    }
    int count = static_cast<int>(m_items.size());
    m_selectedIndex = (m_selectedIndex - 1 + count) % count;
    updateColors();
}

void Menu::moveDown()
{
    if (m_items.empty())
    {
        return;
    }
    int count = static_cast<int>(m_items.size());
    m_selectedIndex = (m_selectedIndex + 1) % count;
    updateColors();
}

void Menu::resetSelection()
{
    m_selectedIndex = 0;
    updateColors();
}

void Menu::draw(sf::RenderTarget& target) const
{
    for (const auto& item : m_items)
    {
        target.draw(item);
    }
}