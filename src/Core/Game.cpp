#include <cassert>
#include <Core/Game.h>
#include <Core/World.h>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

bool Game::init(const GameCreateInfo& createInfo)
{
	assert(m_window == nullptr && m_world == nullptr && "Game is already initialized, we are about to leak memory");

	m_window = new sf::RenderWindow({ createInfo.screenWidth, createInfo.screenHeight }, createInfo.gameTitle);
	m_window->setFramerateLimit(createInfo.frameRateLimit);
	m_world = new World();
	const bool loadOk = m_world->load();

	sf::Vector2u size = m_window->getSize();
	m_world->setWorldBounds( sf::FloatRect(0.f, 0.f, static_cast<float>(size.x), static_cast<float>(size.y)) );

	return loadOk;
}

Game::~Game()
{
	delete m_world;
	m_world = nullptr;
	delete m_window;
	m_window = nullptr;
}

bool Game::isRunning() const 
{ 
	return m_window->isOpen();
}

void Game::update(uint32_t dt)
{
	sf::Event event;
	while (m_window->pollEvent(event))
	{
		if (event.type == sf::Event::Closed)
		{
			m_window->close();
		}
		m_stateManager.handleInput(event);
	}
}

void Game::render()
{
	m_window->clear();
	if (m_world)
	{
		m_world->render(*m_window);
	}
	m_window->display();
}

void Game::resetWorld()
{
	delete m_world;
	m_world = nullptr;
	m_world = new World();

	sf::Vector2u size = m_window->getSize();

	m_world->setWorldBounds( sf::FloatRect(0.f, 0.f, static_cast<float>(size.x), static_cast<float>(size.y)) );
	m_world->load();
}