#pragma once
#include <cstdint>
#include <vector>
#include <Gameplay/Ball.h>
#include <Core/ScoreSystem.h>
#include <Core/Chronometer.h>
#include <Core/SpawnPool.h>
#include <Core/LevelManager.h>

class Actor;

namespace sf
{
	class RenderWindow;
}

namespace tmx
{
	class Map;
}

class MapLayer;

class World
{
	public:
		~World();

		void loadNewLevel(int level);
		bool load();
		bool isGameOver() const { return m_gameOver; }

		void update(uint32_t dt);
		void render(sf::RenderWindow& window);
		void checkCollisions();

		Actor* getActor() const { return m_actor; }
		ScoreSystem m_scoreSystem;
		const ScoreSystem& getScoreSystem() const { return m_scoreSystem; }
		bool isTimeUp() const { return m_timer.isTimeUp(); }
		void setWorldBounds(const sf::FloatRect& bounds);
		const sf::FloatRect& getWorldBounds() const;

		float m_boosterTimer = 0.f;
		float m_nextBoosterTime = 0.f;
		void updateBoosterSpawner(float dt);
		void applyBoosterToPlayer(Actor* actor, BoosterType type);

		bool isLevelCompleted() const { return m_levelCompleted; }
		bool isGameCompleted() const { return m_gameCompleted; }
		int getCurrentLevel() const { return m_currentLevel; }
		const LevelManager& getScoreTarget() const
		{
			return m_levelManager;
		}

		void advanceLevel()
		{
			m_currentLevel++;
			m_levelCompleted = false;
		}

	private:
		Actor* m_actor{ nullptr };
		sf::FloatRect m_worldBounds;
		Chronometer m_timer;

		tmx::Map* m_map{ nullptr };
		MapLayer* m_layerZero{ nullptr };
		MapLayer* m_layerOne{ nullptr };
		MapLayer* m_layerTwo{ nullptr };

		SpawnPool m_spawnPool;
		LevelManager m_levelManager;
		int m_currentLevel = 1;
		bool m_gameOver = false;
		bool m_levelCompleted = false;
		bool m_gameCompleted = false;
};