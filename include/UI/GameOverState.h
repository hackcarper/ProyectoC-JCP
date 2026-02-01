#pragma once
#include <UI/StateManager.h>
#include <Core/Game.h>
#include <SFML/Graphics.hpp>

class GameOverState : public State
{
public:
    GameOverState(StateManager& manager, Game& game);
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    StateManager& m_manager;
    Game& m_game;
    sf::Font m_font;
    sf::Text m_text;
};