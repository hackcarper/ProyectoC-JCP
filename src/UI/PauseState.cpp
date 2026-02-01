#include <UI/PauseState.h>
#include <UI/GamingState.h>

PauseState::PauseState(StateManager& manager, Game& game)
    : m_manager(manager), m_game(game)
{
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setString("PAUSE MENU\n\n  PRESS ESC\n\n    TO PLAY");
    m_text.setCharacterSize(40);
    m_text.setFillColor(sf::Color::Yellow);
    m_text.setPosition(250, 150);
}

void PauseState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape)
    {
        m_manager.changeState<GamingState>(m_manager, m_game);
    }
}

void PauseState::update(float) {}

void PauseState::render(sf::RenderWindow& window)
{
    window.clear();
    window.draw(m_text);
    window.display();
}