#include <UI/HUD.h>
#include <Core/World.h>
#include <Gameplay/Player.h>

void HUD::init()
{
    m_heartTexture.loadFromFile("Data/Images/Entities/heart.png");
    m_heartSprite.setTexture(m_heartTexture);
    m_heartSprite.setScale(0.05f, 0.05f);

    m_font.loadFromFile("Data/Fonts/arcade.ttf");
    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(24);
    m_scoreText.setFillColor(sf::Color::White);
    m_scoreText.setPosition(590.f, 25.f);
}

void HUD::update(const World& world)
{
    if (auto* player = static_cast<Player*>(world.getActor()))
    {
        m_lives = player->getLives();
    }
    int score = world.getScoreSystem().getScore();
    int target = world.getScoreTarget().scoreToWin;

    m_scoreText.setString( "SCORE: " + std::to_string(score) + "/" + std::to_string(target) );
}

void HUD::render(sf::RenderWindow& window)
{
    window.draw(m_scoreText);

    for (int i = 0; i < m_lives; ++i)
    {
        m_heartSprite.setPosition(10.f + i * 40.f, 25.f);
        window.draw(m_heartSprite);
    }
}