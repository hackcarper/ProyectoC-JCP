#include <Core/AssetManager.h>
#include <Core/World.h>
#include <Gameplay/Player.h>
#include <Render/SFMLOrthogonalLayer.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <tmxlite/Map.hpp>

World::~World()
{
	delete m_actor;
	delete m_layerZero;
	delete m_layerOne;
	delete m_layerTwo;
	delete m_map;
}

void World::loadNewLevel(int level)
{
	m_levelManager.levelNumber = level;
	m_levelManager.maxLevelNumber = 3;
	m_levelManager.initialBallCount = 2 + (level - 1);
	m_levelManager.initialBallSize = BallSize::Large;
	m_levelManager.scoreToWin = 2000 + (level - 1) * 1000;
	m_levelManager.timeLimit = 30.f + (level - 1) * 5.f;

	m_scoreSystem.reset();
	m_scoreSystem.setVictoryScore(m_levelManager.scoreToWin);
	m_timer.init(m_levelManager.timeLimit);

	m_spawnPool.cleanupAll();
	float spacing = 700.f / (m_levelManager.initialBallCount + 1);

	for (int i = 0; i < m_levelManager.initialBallCount; ++i)
	{
		float x = spacing * (i + 1);

		sf::Vector2f pos(x, 100.f);
		sf::Vector2f vel( ( i % 2 == 0 ? 150.f : -150.f ), -250.f );

		m_spawnPool.spawnBall(pos, vel, m_levelManager.initialBallSize);
	}
}

bool World::load()
{
	m_timer.init(30.f);
	constexpr float millisecondsToSeconds = 1 / 1000.f;

	AssetManager::getInstance()->clear();
	sf::Texture* playerTexture = AssetManager::getInstance()->loadTexture("Data/Images/Entities/gunboy.png");
	Player::PlayerDescriptor playerDescriptor;
	playerDescriptor.texture = playerTexture;
	playerDescriptor.position = { 175.f, 460.f };
	playerDescriptor.speed = { 400.f, .0f };

	Player* player = new Player();
	player->setSpawnPool(&m_spawnPool);
	const bool initOk = player->init(playerDescriptor);
	m_actor = player;

	m_map = new tmx::Map();
	m_map->load("Data/Levels/demo.tmx");

	m_layerZero = new MapLayer(*m_map, 0);
	m_layerOne = new MapLayer(*m_map, 1);
	m_layerTwo = new MapLayer(*m_map, 2);

	sf::Vector2f mapaPos(0.f, 90.f);
	m_layerZero->setOffset(mapaPos);
	m_layerOne->setOffset(mapaPos);
	m_layerTwo->setOffset(mapaPos);

	m_nextBoosterTime = 3.f + static_cast<float>(rand() % 5);

	loadNewLevel(m_currentLevel);

	return initOk;
}

void World::update(uint32_t deltaMilliseconds)
{
	float dt = deltaMilliseconds / 1000.f;
	m_timer.update(dt);

	if (m_actor)
	{
		m_actor->update(dt, m_worldBounds);
	}

	if (m_layerZero)
	{
		m_layerZero->update(sf::milliseconds(dt));
	}

	auto* player = dynamic_cast<Player*>(m_actor);
	if (!player)
	{ 
		return;
	}

	float floorY = 520.f;
	float ballSpeedMultiplier = player->isFreezeActive() ? 0.2f : 1.f;
	m_spawnPool.update(dt * ballSpeedMultiplier, floorY);
	updateBoosterSpawner(dt);
	checkCollisions();
	m_spawnPool.cleanupAll();

	if (m_currentLevel >= m_levelManager.maxLevelNumber)
	{
		m_gameCompleted = true;
		return;
	}

	if (m_scoreSystem.hasWon() && m_currentLevel < m_levelManager.maxLevelNumber)
	{
		m_levelCompleted = true;
		m_spawnPool.cleanupAll();
		return;
	}
}

void World::render(sf::RenderWindow& window)
{
	m_timer.render(window);

	if (m_layerZero) { window.draw(*m_layerZero); }
	if (m_layerOne) { window.draw(*m_layerOne); }
	if (m_layerTwo) { window.draw(*m_layerTwo);}

	m_actor->render(window);
	m_spawnPool.render(window);
}

void World::checkCollisions()
{
	Player* player = static_cast<Player*>(m_actor);
	if (!player)
	{
		return;
	}

	auto& balls = m_spawnPool.getBalls();
	auto& harpoons = m_spawnPool.getHarpoons();
	auto& boosters = m_spawnPool.getBoosters();

	m_spawnPool.pendingSpawns.clear();

	for (Ball* ball : balls)
	{
		if (ball->isDead())
		{
			continue;
		}

		if (ball->getBounds().intersects(player->getBounds()))
		{
			player->takeDamage(1);
			ball->kill();
		}
	}

	for (Ball* ball : balls)
	{
		if (ball->isDead())
		{
			continue;
		}

		for (Harpoon* harpoon : harpoons)
		{
			if (harpoon->isDead())
			{
				continue;
			}

			if (ball->getBounds().intersects(harpoon->getBounds()))
			{
				BallSize size = ball->getSize();
				sf::Vector2f pos = ball->getBounds().getPosition();

				ball->kill();
				harpoon->kill();

				m_scoreSystem.addBallScore(size);

				if (size != BallSize::Small)
				{
					BallSize newSize = (size == BallSize::Large) ? BallSize::Medium : BallSize::Small;

					m_spawnPool.pendingSpawns.push_back({ pos, {150.f, -350.f}, newSize });
					m_spawnPool.pendingSpawns.push_back({ pos, {-350.f, -350.f}, newSize });
				}
			}
		}
	}

	for (Booster* booster : boosters)
	{
		if (booster->isDead())
		{
			continue;
		}

		if (booster->getBounds().intersects(player->getBounds()))
		{
			applyBoosterToPlayer(player, booster->getType());
			booster->kill();
		}
	}

	for (auto& s : m_spawnPool.pendingSpawns)
	{
		m_spawnPool.spawnBall(s.pos, s.vel, s.size);
	}

	if (player->getLives() <= 0)
	{
		printf("GAME OVER\n");
		m_gameOver = true;
	}
}

void World::setWorldBounds(const sf::FloatRect& bounds)
{
	m_worldBounds = bounds;
}

const sf::FloatRect& World::getWorldBounds() const
{
	return m_worldBounds;
}

void World::updateBoosterSpawner(float dt)
{
	m_boosterTimer += dt;

	if (m_boosterTimer >= m_nextBoosterTime)
	{
		m_boosterTimer = 0.f;
		m_nextBoosterTime = 3.f + static_cast<float>(rand() % 5);
		int t = rand() % 3;
		BoosterType type = static_cast<BoosterType>(t);
		float x = 50.f + static_cast<float>(rand() % 700);
		float y = 50.f;

		sf::Vector2f pos(x, y);
		sf::Vector2f vel(0.f, 120.f);

		m_spawnPool.spawnBooster(pos, vel, type);
	}
}

void World::applyBoosterToPlayer(Actor* actor, BoosterType type)
{
	Player* player = dynamic_cast<Player*>(actor);
	if (!player)
	{
		return;
	}

	switch (type)
	{
	case BoosterType::Shield:
		player->activateShield(3.f);
		break;

	case BoosterType::Freeze:
		player->activateFreeze(4.f);
		break;

	case BoosterType::Bullet:
		player->activateLongShot(6.f);
		break;
	}
}