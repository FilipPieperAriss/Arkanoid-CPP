#include "EndScreen.h"
#include <sstream>

EndScreen::EndScreen(const sf::Font& font, float windowWidth)
    : Screen(windowWidth),
      m_title(font, "", 54),
      m_scoreText(font, "", 22),
      m_hintText(font, "ENTER - Nowa gra   |   ESC - Menu glowne", 22)
{
    m_title.setFillColor(sf::Color(70, 200, 230));
    m_scoreText.setFillColor(sf::Color(200, 200, 200));
    m_hintText.setFillColor(sf::Color(200, 200, 200));
    centerText(m_hintText, getWindowWidth(), 360.f);
}

void EndScreen::configure(bool victory, int score)
{
    m_title.setString(victory ? "WYGRANA!" : "KONIEC GRY");
    centerText(m_title, getWindowWidth(), 150.f);

    std::ostringstream oss;
    oss << "Twoj wynik: " << score << " pkt";
    m_scoreText.setString(oss.str());
    centerText(m_scoreText, getWindowWidth(), 270.f);
}

void EndScreen::draw(sf::RenderTarget& target) const
{
    target.draw(m_title);
    target.draw(m_scoreText);
    target.draw(m_hintText);
}