#include <UI/GameOverState.h>
#include <UI/MainMenuState.h>

GameOverState::GameOverState(StateManager& manager, Game& game)
    : m_manager(manager), m_game(game)
{
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setString(" GAME OVER\n\nPRESS INTRO\n\n   TO RETRY");
    m_text.setCharacterSize(40);
    m_text.setFillColor(sf::Color::Red);
    m_text.setPosition(250, 200);
}

void GameOverState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
    {
        m_game.resetWorld();
        m_manager.changeState<MainMenuState>(m_manager, m_game);
    }
}

void GameOverState::update(float) {}

void GameOverState::render(sf::RenderWindow& window)
{
    window.clear();
    window.draw(m_text);
    window.display();
}