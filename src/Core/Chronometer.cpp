#include <Core/Chronometer.h>
#include <iostream>
#include <sstream>
#include <iomanip>

void Chronometer::init(float startSeconds)
{
    m_timeLeft = startSeconds;
    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_text.setFont(m_font);
    m_text.setCharacterSize(28);
    m_text.setFillColor(sf::Color::White);

    updateText();
}

void Chronometer::update(float dt)
{
    if (m_timeLeft <= 0.f)
    {
        return;
    }

    m_timeLeft -= dt;

    if (m_timeLeft < 0.f)
    {
        m_timeLeft = 0.f;
    }

    updateText();
}

void Chronometer::render(sf::RenderWindow& window)
{
    auto bounds = m_text.getLocalBounds();
    m_text.setPosition(300, 20.f);
    window.draw(m_text);
}

void Chronometer::updateText()
{
    std::ostringstream ss;
    ss << "TIME: " << std::fixed << std::setprecision(1) << m_timeLeft;
    m_text.setString(ss.str());
}