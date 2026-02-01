#include <UI/NextLevelState.h>
#include <Core/World.h>
#include <UI/GamingState.h>

NextLevelState::NextLevelState(StateManager& manager, Game& game, int nextLevel)
    : m_manager(manager), m_game(game), m_nextLevel(nextLevel)
{
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setCharacterSize(40);
    m_text.setFillColor(sf::Color::Yellow);
    m_text.setString( "LEVEL COMPLETE!\n\n         LEVEL " + std::to_string(m_nextLevel) + "\n\n   PRESS ENTER");
    m_text.setPosition(200.f, 150.f);
}

void NextLevelState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
    {
        m_game.getWorld()->loadNewLevel(m_nextLevel);
        m_manager.changeState<GamingState>(m_manager, m_game);
    }
}

void NextLevelState::update(float) {}

void NextLevelState::render(sf::RenderWindow& window)
{
    window.clear(sf::Color::Black);
    window.draw(m_text);
    window.display();
}