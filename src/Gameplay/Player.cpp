#include <Gameplay/Player.h>
#include <SFML/Window/Keyboard.hpp>

Player::~Player() {}

bool Player::init(const PlayerDescriptor& playerDescriptor)
{
	if (!Actor::init(playerDescriptor))
	{
	    return false;
    }
	
	m_speed = playerDescriptor.speed;

	m_anim.bindSprite(&m_sprite);

	m_anim.addAnimation(PlayerAnimState::Idle, { { { {0, 15, 80, 90} } }, 0.3f, true });

	m_anim.addAnimation(PlayerAnimState::Walk, { {
			{80, 115, 80, 90},
			{240, 115, 80, 90}},
		    0.15f, true });

	m_anim.addAnimation(PlayerAnimState::ShootUp, { { {100, 385, 100, 90} }, 0.5f, false });

	m_anim.setState(PlayerAnimState::Idle);

	return true;
}

void Player::setSpawnPool(SpawnPool* pool)
{
	m_spawnPool = pool;
}

void Player::shoot()
{
	if (!m_spawnPool)
	{ 
		return;
	}

	if (m_shootCooldown <= 0.f)
	{
		sf::Vector2f position{ m_position.x + m_sprite.getGlobalBounds().width / 2.f - 2.f, m_position.y };
		float length = isLongShotActive() ? 120.f : 20.f;
		m_spawnPool->spawnHarpoon(position, 700.f, length);
		m_shootCooldown = 0.5f;
	}
	m_animState = PlayerAnimState::ShootUp;
}

void Player::update(float dt) {}

void Player::update(float dt, const sf::FloatRect& worldBounds)
{
	bool moving = false;

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
	{
		m_direction.x = -1.0f;
		m_facingRight = false;
		moving = true;
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
	{
		m_direction.x = 1.0f;
		m_facingRight = true;
		moving = true;
	}
	else
	{
		m_direction.x = .0f;
	}

	if (m_anim.getState() != m_animState)
	{
		m_anim.setState(m_animState);
	}
	m_anim.update(dt);

	if (m_facingRight)
	{
		m_sprite.setScale(1.3f, 1.3f);
		m_sprite.setOrigin(0.f, 0.f);
	}
	else
	{
		m_sprite.setScale(-1.3f, 1.3f);
		m_sprite.setOrigin( static_cast<float>(m_sprite.getTextureRect().width), 0.f );
	}

	bool shooting = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

	if (shooting)
	{
		m_animState = PlayerAnimState::ShootUp;
	}
	else if (moving)
	{
		m_animState = PlayerAnimState::Walk;
	}
	else {

		m_animState = PlayerAnimState::Idle;
	}

	m_position.x += (m_direction.x * m_speed.x * dt);
	m_position.y += (m_direction.y * m_speed.y * dt);

	setCollider();
	auto bounds = m_sprite.getGlobalBounds();

	if (bounds.left < worldBounds.left)
	{
		m_position.x = worldBounds.left;
	}

	if (bounds.left + bounds.width > worldBounds.width)
	{
		m_position.x = worldBounds.width - bounds.width;
	}
	
	m_sprite.setPosition(m_position);

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		shoot();
	}

	if (m_shootCooldown > 0.f)
	{
		m_shootCooldown -= dt;
	}

	if (m_facingRight)
	{
		m_sprite.setOrigin(0.f, 0.f);
	}

	if (m_shield)
	{
		m_shieldTimer -= dt;
		if (m_shieldTimer <= 0.f)
			m_shield = false;
	}

	float radius = bounds.width * 0.6f;
	m_shieldAura.setRadius(radius);
	m_shieldAura.setOrigin(radius, radius);
	m_shieldAura.setFillColor(sf::Color(80, 160, 255, 60));
	m_shieldAura.setOutlineThickness(3.f);
	m_shieldAura.setOutlineColor(sf::Color(120, 200, 255, 180));

	if (m_shieldTimer > 0.f)
	{
		m_auraPulseTimer += dt;
		float pulse = 1.f + std::sin(m_auraPulseTimer * 4.f) * 0.05f;
		m_shieldAura.setScale(pulse, pulse);

		auto bounds = m_sprite.getGlobalBounds();
		sf::Vector2f center = { bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f };

		m_shieldAura.setPosition(center);
	}

	if (m_freeze)
	{
		m_freezeTimer -= dt;
		if (m_freezeTimer <= 0.f)
		{
			m_freeze = false;
		}
	}

	if (m_longShot)
	{
		m_longShotTimer -= dt;
		if (m_longShotTimer <= 0.f)
		{
			m_longShot = false;
		}
	}

	Actor::update(dt, worldBounds);
}

void Player::render(sf::RenderWindow& window)
{
	if (m_shieldTimer > 0.f)
	{
		window.draw(m_shieldAura);
	}

	Actor::render(window);
}

void Player::setCollider()
{
    auto bounds = m_sprite.getGlobalBounds();

    float shrinkX = bounds.width * 0.1f;
    float shrinkY = bounds.height * 0.1f;

    m_collider.left = bounds.left + shrinkX / 2.f;
    m_collider.top = bounds.top + shrinkY / 2.f;
    m_collider.width = bounds.width - shrinkX;
    m_collider.height = bounds.height - shrinkY;
}

void Player::takeDamage(int amount)
{
	if (m_shield)
	{
		return;
	}

	Actor::takeDamage(amount);
}

void Player::activateShield(float time)
{
	m_shield = true;
	m_shieldTimer = time;
	m_auraPulseTimer = 0.f;
}

void Player::activateFreeze(float time)
{
	m_freeze = true;
	m_freezeTimer = time;
}

bool Player::isFreezeActive() const
{
	return m_freezeTimer > 0.f;
}

void Player::activateLongShot(float time)
{
	m_longShot = true;
	m_longShotTimer = time;
}

bool Player::isLongShotActive() const
{
	return m_longShotTimer > 0.f;
}