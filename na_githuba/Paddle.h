#ifndef PADDLE_H
#define PADDLE_H

#include <SFML/Graphics.hpp>

class Paddle
{
private:
    sf::Vector2f m_position;
    sf::Vector2f m_size;
    float m_speed;
    sf::RectangleShape m_shape;

public:
    Paddle(const sf::Vector2f& startPos, const sf::Vector2f& size, float speed);

    void moveLeft(float dt);
    void moveRight(float dt);
    bool setPosition(const sf::Vector2f& pos);
    void draw(sf::RenderTarget& target) const;

    sf::Vector2f getPosition() const { return m_position; }
    sf::Vector2f getSize() const { return m_size; }
    float getSpeed() const { return m_speed; }
};

#endif