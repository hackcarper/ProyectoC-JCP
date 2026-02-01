#pragma once
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

class Chronometer
{
public:
    void init(float startSeconds);
    void update(float dt);
    void render(sf::RenderWindow& window);
    bool isTimeUp() const { return m_timeLeft <= 0.f; }
    void updateText();

private:
    float m_timeLeft = 0.f;
    sf::Font m_font;
    sf::Text m_text;
};