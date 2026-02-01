#pragma once
#include <SFML/Graphics.hpp>

enum class BallSize
{
    Large,
    Medium,
    Small
};

class Ball
{
public:
    Ball(sf::Vector2f position, sf::Vector2f velocity, BallSize size);
    void update(float dt, float floorY);
    void render(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    BallSize getSize() const { return m_size; }
    bool isDead() const { return m_dead; }
    void kill() { m_dead = true; }

    float m_radius;

private:
    sf::CircleShape m_shape;
    sf::Vector2f m_velocity;
    BallSize m_size;
    bool m_dead = false;
};