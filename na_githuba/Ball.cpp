#include "Ball.h"

Ball::Ball(const sf::Vector2f& startPos, const sf::Vector2f& startVel, float radius)
    : m_position(startPos),
      m_velocity(startVel),
      m_radius(radius)
{
    if (m_radius <= 0.f)
    {
        m_radius = 10.f;
    }
    if (m_velocity.x == 0.f && m_velocity.y == 0.f)
    {
        m_velocity = {220.f, -260.f};
    }

    m_shape.setRadius(m_radius);
    m_shape.setOrigin({m_radius, m_radius});
    m_shape.setPosition(m_position);
    m_shape.setFillColor(sf::Color(255, 220, 80));
}

void Ball::move(float dt)
{
    if (dt <= 0.f)
    {
        return;
    }
    m_position.x += m_velocity.x * dt;
    m_position.y += m_velocity.y * dt;
    m_shape.setPosition(m_position);
}

void Ball::bounceX()
{
    m_velocity.x = -m_velocity.x;
}

void Ball::bounceY()
{
    m_velocity.y = -m_velocity.y;
}

bool Ball::setPosition(const sf::Vector2f& pos)
{
    m_position = pos;
    m_shape.setPosition(m_position);
    return true;
}

bool Ball::setVelocity(const sf::Vector2f& vel)
{
    if (vel.x == 0.f && vel.y == 0.f)
    {
        return false;
    }
    m_velocity = vel;
    return true;
}

void Ball::reset(const sf::Vector2f& pos, const sf::Vector2f& vel)
{
    setPosition(pos);
    if (!setVelocity(vel))
    {
        m_velocity = {220.f, -260.f};
    }
}

void Ball::draw(sf::RenderTarget& target) const
{
    target.draw(m_shape);
}