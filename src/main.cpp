#include <cstdio>
#include <fstream>
#include <string>
#include <Core/Game.h>
#include <SFML/Audio.hpp>
#include <SFML/System/Clock.hpp>
#include <Utils/Constants.h>
#include <UI/StateManager.h>
#include <UI/MainMenuState.h>

bool loadGameConfig(const std::string& filename, Game::GameCreateInfo& gameCI)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.find("gameTitle=") == 0)
            gameCI.gameTitle = line.substr(10);
        else if (line.find("screenWidth=") == 0)
            gameCI.screenWidth = std::stoul(line.substr(12));
        else if (line.find("screenHeight=") == 0)
            gameCI.screenHeight = std::stoul(line.substr(13));
        else if (line.find("frameRateLimit=") == 0)
            gameCI.frameRateLimit = std::stoul(line.substr(15));
    }
    return true;
}

int main()
{
    Game::GameCreateInfo gameCI;
    if (!loadGameConfig("Data/Files/WindowConfig.txt", gameCI))
    {
        printf("Could not load config file, using defaults\n");

        gameCI.gameTitle = GAME_TITLE;
        gameCI.screenWidth = 800u;
        gameCI.screenHeight = 600u;
        gameCI.frameRateLimit = 60u;
    }

    Game game;
    const bool gameInitialized = game.init(gameCI);

    if (gameInitialized == false)
    {
        printf("Game could not be initialized\n");
        return 0;
    }

    StateManager states;
    states.changeState<MainMenuState>(states, game);

    sf::Clock clock;
    sf::Music music;
    if (!music.openFromFile("Data/Music/arcade_theme.ogg"))
    {
        printf("Music could not be initialized");
        return -1;
    }

    music.setLoop(true);
    music.play();

    while (game.isRunning())
    {
        const sf::Time elapsed = clock.restart();
        
        sf::Event event;
        while (game.getWindow()->pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                game.getWindow()->close();
            }
            states.handleInput(event);
        }
        states.update(elapsed.asMilliseconds());
        states.render(*game.getWindow());
    }
}