#include <Gameplay/Actor.h>
#include <SFML/Graphics/RenderWindow.hpp>

bool Actor::init(const ActorDescriptor& actorDescriptor)
{
	m_sprite.setTexture(*actorDescriptor.texture);
	m_position = actorDescriptor.position;
	m_sprite.setPosition(actorDescriptor.position);
	m_sprite.setScale(actorDescriptor.scale, actorDescriptor.scale);

	return true;
}

void Actor::update(float dt, const sf::FloatRect& worldBounds)
{
	if (m_invincibleTimer > 0.f)
	{
		m_invincibleTimer -= dt;
		m_blinkTimer -= dt;

		if (m_blinkTimer <= 0.f)
		{
			m_visible = !m_visible;
			m_blinkTimer = 0.1f;
		}
	}
	else
	{
		m_visible = true;
	}

	m_sprite.setPosition(m_position);
}

void Actor::render(sf::RenderWindow& window)
{
	if (m_visible)
	{
		window.draw(m_sprite);
	}
}

void Actor::takeDamage(int amount)
{
	if (m_invincibleTimer > 0.f)
	{
		return;
	}

	m_lives -= amount;

	if (m_lives < 0)
	{
		m_lives = 0;
	}

	m_invincibleTimer = 1.5f;
	m_blinkTimer = 0.1f;
}

sf::FloatRect Actor::getBounds() const
{
	return m_sprite.getGlobalBounds();
}