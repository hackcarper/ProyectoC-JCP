#pragma once
#include <SFML/Graphics.hpp>

class Harpoon
{
public:
    Harpoon(const sf::Vector2f& position, float speed, float length);
    void update(float dt);
    void render(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool isOffScreen() const;
    bool isDead() const { return m_dead; }
    void kill() { m_dead = true; }

private:
    sf::RectangleShape m_shape;
    float m_speed;
    bool m_dead = false;
};