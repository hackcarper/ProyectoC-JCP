#include <UI/MainMenuState.h>
#include <UI/GamingState.h>

MainMenuState::MainMenuState(StateManager& manager, Game& game)
    : m_manager(manager), m_game(game)
{
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setString("PROJECT  C++\n\n\n   NEW GAME\n\n PRESS INTRO");
    m_text.setCharacterSize(40);
    m_text.setFillColor(sf::Color::Yellow);
    m_text.setPosition(250, 100);
}

void MainMenuState::handleInput(const sf::Event& event)
{
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Enter)
    {
        m_manager.changeState<GamingState>(m_manager, m_game);
    }
}

void MainMenuState::update(float) {}

void MainMenuState::render(sf::RenderWindow& window)
{
    window.clear();
    window.draw(m_text);
    window.display();
}