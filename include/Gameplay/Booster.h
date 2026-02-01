#pragma once
#include <SFML/Graphics.hpp>

enum class BoosterType
{
    Shield,
    Freeze,
    Bullet
};

class Booster
{
public:
    Booster(sf::Vector2f position, sf::Vector2f velocity, BoosterType type);
    void update(float dt, float floorY);
    void render(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    BoosterType getType() const { return m_type; }
    bool isDead() const { return m_dead; }
    void kill() { m_dead = true; }

    float m_radius;

private:
    sf::CircleShape m_shape;
    sf::Vector2f m_velocity;
    BoosterType m_type;
    bool m_dead = false;
};