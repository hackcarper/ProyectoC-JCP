#pragma once
#include <memory>
#include <UI/State.h>
#include <SFML/Window/Event.hpp>

class StateManager
{
public:
    template<typename T, typename... Args>
    void changeState(Args&&... args)
    {
        m_state = std::make_unique<T>(std::forward<Args>(args)...);
    }

    void handleInput(const sf::Event& event)
    {
        if (m_state)
        {
            m_state->handleInput(event);
        }
    }

    void update(float dt)
    {
        if (m_state)
        {
            m_state->update(dt);
        }
    }

    void render(sf::RenderWindow& window)
    {
        if (m_state)
        {
            m_state->render(window);
        }
    }

private:
    std::unique_ptr<State> m_state;
};