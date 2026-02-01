#include <Gameplay/Harpoon.h>

Harpoon::Harpoon(const sf::Vector2f& position, float speed, float length)
    : m_speed(speed)
{
    m_shape.setSize({ 4.f, length });
    m_shape.setFillColor(sf::Color::Red);
    m_shape.setPosition(position);
}

void Harpoon::update(float dt)
{
    m_shape.move(0.f, -m_speed * dt);
}

void Harpoon::render(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

sf::FloatRect Harpoon::getBounds() const
{ 
    return m_shape.getGlobalBounds();
}

bool Harpoon::isOffScreen() const
{
    return m_shape.getPosition().y + m_shape.getSize().y < 0.f;
}