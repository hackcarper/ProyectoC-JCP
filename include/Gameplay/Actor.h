#pragma once
#include <Gameplay/GameObject.h>
#include <SFML/Graphics/Sprite.hpp>

class Actor : public GameObject
{
public:
	struct ActorDescriptor
	{
		sf::Vector2f position;
		sf::Texture* texture{ nullptr };
		float scale{ 1.0f };
	};

	virtual ~Actor() = default;

	int getLives() const { return m_lives; }
	sf::FloatRect getBounds() const;

	bool init(const ActorDescriptor& actorDescriptor);
	virtual void update(float dt, const sf::FloatRect& worldBounds);
	void render(sf::RenderWindow& window) override;
	virtual void takeDamage(int amount);

protected:
	sf::Sprite m_sprite;
	int m_lives = 5;
	float m_invincibleTimer = 0.f;
	float m_blinkTimer = 0.f;
	bool m_visible = true;
};