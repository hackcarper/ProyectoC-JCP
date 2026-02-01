#pragma once
#include <vector>
#include <Gameplay/Actor.h>
#include <Gameplay/Harpoon.h>
#include <Core/SpawnPool.h>
#include <Core/AnimationManager.h>

enum class PlayerAnimState
{
	Idle,
	Walk,
	ShootUp
};

class Player : public Actor
{
public:
	struct PlayerDescriptor : ActorDescriptor
	{
		sf::Vector2f speed{ .0f, .0f };
	};

	~Player();

	sf::FloatRect m_collider;

	AnimationManager<PlayerAnimState> m_anim;
	PlayerAnimState m_animState = PlayerAnimState::Idle;

	bool init(const PlayerDescriptor& actorDescriptor);
	void setSpawnPool(SpawnPool* pool);
	void shoot();
	void takeDamage(int amount) override;
	void update(float dt) override;
	void update(float deltaMilliseconds, const sf::FloatRect& worldBounds) override;
	void setCollider();
	void render(sf::RenderWindow& window);
	sf::CircleShape m_shieldAura;

	bool m_shield = false;
	bool m_freeze = false;
	bool m_longShot = false;

	float m_auraPulseTimer = 0.f;
	float m_shieldTimer = 0.f;
	float m_freezeTimer = 0.f;
	float m_longShotTimer = 0.f;

	void activateShield(float time);
	void activateFreeze(float time);
	void activateLongShot(float time);

	bool isFreezeActive() const;
	bool isLongShotActive() const;

private:
	sf::Vector2f m_direction{ .0f, .0f };
	sf::Vector2f m_speed{ .0f, .0f };
	SpawnPool* m_spawnPool = nullptr;
	float m_shootCooldown = 0.f;
	bool m_facingRight = true;
};