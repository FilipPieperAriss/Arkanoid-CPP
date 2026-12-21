#include "ScoresScreen.h"
#include <sstream>
#include <cstddef>

ScoresScreen::ScoresScreen(const sf::Font& font, float windowWidth)
    : Screen(windowWidth),
      m_font(font),
      m_title(font, "OSTATNIE WYNIKI", 54),
      m_hintText(font, "Wcisnij ESC, aby wrocic do menu", 22)
{
    m_title.setFillColor(sf::Color(70, 200, 230));
    centerText(m_title, getWindowWidth(), 70.f);

    m_hintText.setFillColor(sf::Color(200, 200, 200));
    centerText(m_hintText, getWindowWidth(), 510.f);
}

void ScoresScreen::setScores(const std::vector<int>& scores)
{
    m_lines.clear();
    if (scores.empty())
    {
        m_lines.emplace_back(m_font, "Brak zapisanych wynikow.", 22);
        m_lines.back().setFillColor(sf::Color(200, 200, 200));
        centerText(m_lines.back(), getWindowWidth(), 240.f);
        return;
    }

    m_lines.reserve(scores.size());
    for (std::size_t i = 0; i < scores.size(); ++i)
    {
        std::ostringstream oss;
        oss << (i + 1) << ".  " << scores[i] << " pkt";
        m_lines.emplace_back(m_font, oss.str(), 22);
        m_lines.back().setFillColor(sf::Color(200, 200, 200));
        centerText(m_lines.back(), getWindowWidth(), 190.f + static_cast<float>(i) * 48.f);
    }
}

void ScoresScreen::draw(sf::RenderTarget& target) const
{
    target.draw(m_title);
    for (const auto& line : m_lines)
    {
        target.draw(line);
    }
    target.draw(m_hintText);
}