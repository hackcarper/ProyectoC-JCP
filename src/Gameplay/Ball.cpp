#include <Gameplay/Ball.h>

static float getRadius(BallSize size)
{
    switch (size)
    {
    case BallSize::Large:  return 32.f;
    case BallSize::Medium: return 20.f;
    case BallSize::Small:  return 10.f;
    }
    return 10.f;
}

Ball::Ball(sf::Vector2f position, sf::Vector2f velocity, BallSize size)
    : m_velocity(velocity), m_size(size)
{
    m_radius = getRadius(size);
    m_shape.setRadius(m_radius);
    auto bounds = m_shape.getLocalBounds();
    m_shape.setOrigin(bounds.width / 100.f, bounds.height / 100.f);
    m_shape.setFillColor(sf::Color::Green);
    m_shape.setPosition(position);
}

void Ball::update(float dt, float floorY)
{
    m_velocity.y += 550.f * dt;
    float speedFactor = 0.3f;
    m_shape.move(m_velocity * dt * speedFactor);

    auto position = m_shape.getPosition();
    float radius = m_shape.getRadius();

    if (position.y + radius >= floorY)
    {
        position.y = floorY - radius;
        m_velocity.y = -m_velocity.y * 0.95f;
    }

    if (position.x - radius < 0 || position.x + radius > 800)
    {
        m_velocity.x = -m_velocity.x;
    }

    m_shape.setPosition(position);
}

void Ball::render(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

sf::FloatRect Ball::getBounds() const
{
    return m_shape.getGlobalBounds();
}