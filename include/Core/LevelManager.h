#pragma once
#include <Gameplay/Ball.h>

struct LevelManager
{
    int levelNumber = 0;
    int maxLevelNumber = 2;
    int initialBallCount = 2;
    BallSize initialBallSize = BallSize::Large;
    int scoreToWin = 0;
    float timeLimit = 30.f;
};