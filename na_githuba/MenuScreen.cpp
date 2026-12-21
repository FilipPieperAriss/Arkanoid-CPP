#include "MenuScreen.h"

MenuScreen::MenuScreen(const sf::Font& font,
                       const std::string& title,
                       const std::vector<std::string>& labels,
                       const std::string& hint,
                       float windowWidth,
                       float windowHeight,
                       bool hasOverlay)
    : Screen(windowWidth),
      m_hasOverlay(hasOverlay),
      m_overlay({windowWidth, windowHeight}),
      m_title(font, title, 54),
      m_menu(font, labels, windowWidth, hasOverlay ? 240.f : 220.f, 65.f),
      m_hintText(font, hint, 22),
      m_statusText(font, "", 22)
{
    m_overlay.setFillColor(sf::Color(0, 0, 0, 175));
    m_title.setFillColor(sf::Color(70, 200, 230));
    centerText(m_title, getWindowWidth(), hasOverlay ? 110.f : 80.f);

    m_hintText.setFillColor(sf::Color(200, 200, 200));
    centerText(m_hintText, getWindowWidth(), 500.f);

    m_statusText.setFillColor(sf::Color(200, 200, 200));
}

int MenuScreen::handleKey(sf::Keyboard::Scancode key)
{
    if (key == sf::Keyboard::Scancode::Up)
    {
        m_menu.moveUp();
    }
    else if (key == sf::Keyboard::Scancode::Down)
    {
        m_menu.moveDown();
    }
    else if (key == sf::Keyboard::Scancode::Enter)
    {
        return m_menu.getSelectedItem();
    }
    return -1;
}

void MenuScreen::resetSelection()
{
    m_menu.resetSelection();
}

void MenuScreen::setStatusMessage(const std::string& message)
{
    m_statusText.setString(message);
    centerText(m_statusText, getWindowWidth(), m_hasOverlay ? 480.f : 545.f);
}

void MenuScreen::draw(sf::RenderTarget& target) const
{
    if (m_hasOverlay)
    {
        target.draw(m_overlay);
    }
    target.draw(m_title);
    m_menu.draw(target);
    if (!m_hintText.getString().isEmpty())
    {
        target.draw(m_hintText);
    }
    if (!m_statusText.getString().isEmpty())
    {
        target.draw(m_statusText);
    }
}