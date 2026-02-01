#pragma once
#include <UI/StateManager.h>
#include <Core/Game.h>
#include <Core/World.h>
#include <UI/HUD.h>

class GamingState : public State
{
public:
    GamingState(StateManager& manager, Game& game);
    void handleInput(const sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;

private:
    StateManager& m_manager;
    Game& m_game;
    World* m_world;
    HUD m_hud;
};