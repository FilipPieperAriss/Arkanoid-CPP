#include "Paddle.h"

Paddle::Paddle(const sf::Vector2f& startPos, const sf::Vector2f& size, float speed)
    : m_position(startPos),
      m_size(size),
      m_speed(speed)
{
    if (m_size.x <= 0.f)
    {
        m_size.x = 120.f;
    }
    if (m_size.y <= 0.f)
    {
        m_size.y = 20.f;
    }
    if (m_speed <= 0.f)
    {
        m_speed = 450.f;
    }

    m_shape.setSize(m_size);
    m_shape.setOrigin({m_size.x / 2.f, m_size.y / 2.f});
    m_shape.setPosition(m_position);
    m_shape.setFillColor(sf::Color(70, 200, 230));
    m_shape.setOutlineThickness(2.f);
    m_shape.setOutlineColor(sf::Color::White);
}

void Paddle::moveLeft(float dt)
{
    if (dt <= 0.f)
    {
        return;
    }
    m_position.x -= m_speed * dt;
    m_shape.setPosition(m_position);
}

void Paddle::moveRight(float dt)
{
    if (dt <= 0.f)
    {
        return;
    }
    m_position.x += m_speed * dt;
    m_shape.setPosition(m_position);
}

bool Paddle::setPosition(const sf::Vector2f& pos)
{
    if (pos.x < 0.f || pos.y < 0.f)
    {
        return false;
    }
    m_position = pos;
    m_shape.setPosition(m_position);
    return true;
}

void Paddle::draw(sf::RenderTarget& target) const
{
    target.draw(m_shape);
}