#include <UI/GamingState.h>
#include <UI/GameOverState.h>
#include <UI/PauseState.h>
#include <UI/VictoryState.h>
#include <UI/NextLevelState.h>
#include <Gameplay/Player.h>

GamingState::GamingState(StateManager& manager, Game& game)
    : m_manager(manager), m_game(game)
{
    m_world = m_game.getWorld();
    m_hud.init();
}

void GamingState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        m_manager.changeState<PauseState>(m_manager, m_game);
    }
}

void GamingState::update(float dt)
{
    m_world->update(static_cast<uint32_t>(dt));

    if (m_world->isGameOver())
    {
        m_manager.changeState<GameOverState>(m_manager, m_game);
        return;
    }
    
    m_hud.update(*m_world);

    auto* player = static_cast<Player*>(m_world->getActor());
    if (player && player->getLives() <= 0)
    {
        m_manager.changeState<GameOverState>(m_manager, m_game);
        return;
    }

    if (m_world->isTimeUp())
    {
        m_manager.changeState<GameOverState>(m_manager, m_game);
        return;
    }

    if (m_world->isGameCompleted())
    {
        m_manager.changeState<VictoryState>(m_manager, m_game);
        return;
    }
    
    if (m_world->isLevelCompleted() && !m_world->isGameCompleted())
    {
        m_world->advanceLevel();
        m_manager.changeState<NextLevelState>(m_manager, m_game, m_world->getCurrentLevel());
        return;
    }
}

void GamingState::render(sf::RenderWindow& window)
{
    window.clear();
    m_world->render(window);
    m_hud.render(window);
    window.display();
}