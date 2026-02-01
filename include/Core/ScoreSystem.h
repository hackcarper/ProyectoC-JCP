#pragma once
#include <Gameplay/Ball.h>

class ScoreSystem
{
public:
    void reset()
    {
        m_score = 0;
    }

    void addBallScore(BallSize size)
    {
        switch (size)
        {
        case BallSize::Large:  m_score += 100; break;
        case BallSize::Medium: m_score += 200; break;
        case BallSize::Small:  m_score += 300; break;
        }
    }

    int getScore() const
    {
        return m_score;
    }

    bool hasWon() const
    {
        return m_score >= m_victoryScore;
    }

    void setVictoryScore(int score)
    {
        m_victoryScore = score;
    }

private:
    int m_score = 0;
    int m_victoryScore = 2000;
};