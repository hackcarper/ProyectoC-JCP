#pragma once
#include <SFML/Graphics/Sprite.hpp>
#include <unordered_map>

struct AnimFrame
{
    int x;
    int y;
    int w;
    int h;
};

struct Animation
{
    std::vector<AnimFrame> frames;
    float frameTime = 0.15f;
    bool loop = true;
};

template<typename StateEnum>
class AnimationManager
{
public:
    void bindSprite(sf::Sprite* sprite)
    {
        m_sprite = sprite;
    }

    void addAnimation(StateEnum state, const Animation& anim)
    {
        m_animations[state] = anim;
    }

    void setState(StateEnum state)
    {
        if (m_hasState && m_currentState == state)
        {
            return;
        }

        m_currentState = state;
        m_frameIndex = 0;
        m_timer = 0.f;
        m_hasState = true;
        applyFrame();
    }

    void update(float dt)
    {
        if (!m_sprite || !m_hasState)
        {
            return;
        }

        auto it = m_animations.find(m_currentState);
        if (it == m_animations.end())
        {
            return;
        }

        auto& anim = it->second;

        m_timer += dt;

        if (m_timer >= anim.frameTime)
        {
            m_timer = 0.f;
            m_frameIndex++;

            if (m_frameIndex >= anim.frames.size())
            {
                if (anim.loop)
                {
                    m_frameIndex = 0;
                }
                else
                {
                    m_frameIndex = anim.frames.size() - 1;
                }
            }
            applyFrame();
        }
    }

    const AnimFrame& getCurrentFrame() const
    {
        return m_animations.at(m_currentState).frames[m_frameIndex];
    }

    bool isFinished() const
    {
        if (!m_hasState)
        {
            return true;
        }

        auto it = m_animations.find(m_currentState);
        if (it == m_animations.end())
        {
            return true;
        }

        const auto& anim = it->second;
        return !anim.loop && m_frameIndex == anim.frames.size() - 1;
    }

    StateEnum getState() const
    {
        return m_currentState;
    }

    void applyFrame()
    {
        const auto& frame = getCurrentFrame();
        m_sprite->setTextureRect( { frame.x, frame.y, frame.w, frame.h } );
    }

private:
    sf::Sprite* m_sprite = nullptr;
    std::unordered_map<StateEnum, Animation> m_animations;
    StateEnum m_currentState{};
    size_t m_frameIndex = 0;
    float m_timer = 0.f;
    bool m_hasState = false;
};