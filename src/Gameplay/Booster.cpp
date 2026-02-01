#include <Gameplay/Booster.h>

Booster::Booster(sf::Vector2f position, sf::Vector2f velocity, BoosterType type)
    : m_velocity(velocity), m_type(type)
{
    m_radius = 12.f;
    m_shape.setRadius(m_radius);
    m_shape.setOrigin(m_radius, m_radius);
    m_shape.setPosition(position);

    switch (m_type)
    {
    case BoosterType::Shield:
        m_shape.setFillColor(sf::Color::Blue);
        break;
    case BoosterType::Freeze:
        m_shape.setFillColor(sf::Color::White);
        break;
    case BoosterType::Bullet:
        m_shape.setFillColor(sf::Color::Red);
        break;
    }
}

void Booster::update(float dt, float floorY)
{
    if (m_dead)
    {
        return;
    }

    sf::Vector2f movement = m_velocity * dt;
    m_shape.move(movement);

    float bottom = m_shape.getPosition().y + m_radius * 2.f;

    if (bottom >= floorY)
    {
        kill();
    }
}

void Booster::render(sf::RenderWindow& window)
{
    if (!m_dead)
    {
        window.draw(m_shape);
    }
}

sf::FloatRect Booster::getBounds() const
{
    return m_shape.getGlobalBounds();
}