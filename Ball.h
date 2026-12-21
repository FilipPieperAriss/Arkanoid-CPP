#ifndef BALL_H
#define BALL_H

#include <SFML/Graphics.hpp>

class Ball
{
private:
    sf::Vector2f m_position;
    sf::Vector2f m_velocity;
    float m_radius;
    sf::CircleShape m_shape;

public:
    Ball(const sf::Vector2f& startPos, const sf::Vector2f& startVel, float radius);

    void move(float dt);
    void bounceX();
    void bounceY();
    bool setPosition(const sf::Vector2f& pos);
    bool setVelocity(const sf::Vector2f& vel);
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);
    void draw(sf::RenderTarget& target) const;

    sf::Vector2f getPosition() const { return m_position; }
    sf::Vector2f getVelocity() const { return m_velocity; }
    float getRadius() const { return m_radius; }
};

#endif