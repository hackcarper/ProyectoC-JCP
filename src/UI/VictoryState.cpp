#include <UI/VictoryState.h>
#include <UI/MainMenuState.h>

VictoryState::VictoryState(StateManager& manager, Game& game)
    : m_manager(manager), m_game(game)
{
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setString("CONGRATULATIONS!!!\n\n\n         YOU WON!\n\n       PRESS INTRO");
    m_text.setCharacterSize(40);
    m_text.setFillColor(sf::Color::Green);
    m_text.setPosition(200, 100);
}

void VictoryState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
    {
        m_game.resetWorld();
        m_manager.changeState<MainMenuState>(m_manager, m_game);
    }
}

void VictoryState::update(float) {}

void VictoryState::render(sf::RenderWindow& window)
{
    window.clear();
    window.draw(m_text);
    window.display();
}