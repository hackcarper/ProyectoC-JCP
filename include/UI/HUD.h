#pragma once
#include <SFML/Graphics.hpp>
#include <Core/World.h>

class HUD
{
public:
    void init();
    void update(const World& world);
    void render(sf::RenderWindow& window);

private: 
    sf::Font m_font;
    sf::Text m_scoreText;
    sf::Texture m_heartTexture;
    sf::Sprite m_heartSprite;
    int m_lives = 0;
};