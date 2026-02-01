#pragma once
#include <cstdint>
#include <string>
#include <memory>
#include <UI/StateManager.h>

namespace sf
{
	class RenderWindow;
}

class World;

class Game
{
	public:
		struct GameCreateInfo
		{
			std::string gameTitle;
			uint32_t screenWidth;
			uint32_t screenHeight;
			uint32_t frameRateLimit;
		};

		~Game();
		
		bool init(const GameCreateInfo& createInfo);
		bool isRunning() const;
		void update(uint32_t dt);
		void render();
		void resetWorld();
		sf::RenderWindow* getWindow() { return m_window; }
		World* getWorld() { return m_world; }

	private:
		sf::RenderWindow* m_window{nullptr};
		World* m_world{ nullptr };
		StateManager m_stateManager;
};