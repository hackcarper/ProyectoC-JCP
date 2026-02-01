#pragma once
#include <vector>
#include <SFML/System/Vector2.hpp>
#include <Gameplay/Ball.h>
#include <Gameplay/Harpoon.h>
#include <Gameplay/Booster.h>

class SpawnPool
{
public:
    ~SpawnPool();

    struct BallSpawn
    {
        sf::Vector2f pos;
        sf::Vector2f vel;
        BallSize size;
    };
    std::vector<BallSpawn> pendingSpawns;

    void spawnBall(sf::Vector2f position, sf::Vector2f velocity, BallSize size);
    void spawnHarpoon(sf::Vector2f position, float speed, float length);
    void spawnBooster(sf::Vector2f position, sf::Vector2f velocity, BoosterType type);
    void update(float dt, float floorY);
    void render(sf::RenderWindow& window);
    void cleanupAll();

    std::vector<Ball*>& getBalls() { return m_balls; }
    std::vector<Harpoon*>& getHarpoons() { return m_harpoons; }
    std::vector<Booster*>& getBoosters() { return m_boosters; }

private:
    std::vector<Ball*> m_balls;
    std::vector<Harpoon*> m_harpoons;
    std::vector<Booster*> m_boosters;
};