#pragma once
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <UI/StateManager.h>
#include <Core/Game.h>

class NextLevelState : public State
{
public:
    NextLevelState(StateManager& manager, Game& game, int nextLevel);
    void handleInput(const sf::Event& event);
    void update(float dt);
    void render(sf::RenderWindow& window);

private:
    StateManager& m_manager;
    Game& m_game;
    sf::Font m_font;
    sf::Text m_text;
    int m_nextLevel;
};