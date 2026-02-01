#include <Core/SpawnPool.h>
#include <SFML/Graphics/RenderWindow.hpp>

SpawnPool::~SpawnPool()
{
    for (auto* b : m_balls) delete b;
    for (auto* h : m_harpoons) delete h;
    for (auto* bo : m_boosters) delete bo;
}

void SpawnPool::spawnBall(sf::Vector2f position, sf::Vector2f velocity, BallSize size)
{
    m_balls.push_back(new Ball(position, velocity, size));
}

void SpawnPool::spawnHarpoon(sf::Vector2f position, float speed, float length)
{
    m_harpoons.push_back(new Harpoon(position, speed, length));
}

void SpawnPool::spawnBooster(sf::Vector2f position, sf::Vector2f velocity, BoosterType type)
{
    m_boosters.push_back(new Booster(position, velocity, type));
}

void SpawnPool::update(float dt, float floorY)
{
    for (auto* b : m_balls)
    {
        b->update(dt, floorY);
    }

    for (auto* h : m_harpoons)
    {
        h->update(dt);
    }

    for (auto* bo : m_boosters)
    {
        bo->update(dt, floorY);
    }
}

void SpawnPool::render(sf::RenderWindow& window)
{
    for (auto* b : m_balls)
    {
        b->render(window);
    }

    for (auto* h : m_harpoons)
    {
        h->render(window);
    }

    for (auto* bo : m_boosters)
    {
        bo->render(window);
    }
}

void SpawnPool::cleanupAll()
{
    auto clean = [](auto& list)
    {
            for (size_t i = 0; i < list.size();)
            {
                if (list[i]->isDead())
                {
                    delete list[i];
                    list.erase(list.begin() + i);
                }
                else
                {
                    ++i;
                }
            }
    };
    clean(m_balls);
    clean(m_harpoons);
    clean(m_boosters);
}