cmake_minimum_required(VERSION 3.8)
project(ProjectSuperPangC++ LANGUAGES CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

include(FetchContent)

# Download and add SFML as a dependency
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x)
FetchContent_MakeAvailable(SFML)

# Download and add tmxlite (tiled editor loader) as a dependency
FetchContent_Declare(
    TMXLITE
    GIT_REPOSITORY https://github.com/fallahn/tmxlite.git
    GIT_TAG 8f25eb531d26f751e05c60976843f97a6aac9e20
    SOURCE_SUBDIR tmxlite)
FetchContent_MakeAvailable(TMXLITE)


set(PROJECT_HEADERS 
    include/Utils/Constants.h

    include/Core/AssetManager.h
    include/Core/Game.h
    include/Core/World.h
    include/Core/Chronometer.h
    include/Core/ScoreSystem.h
    include/Core/SpawnPool.h
    include/Core/AnimationManager.h
    include/Core/LevelManager.h

    include/Gameplay/Actor.h
    include/Gameplay/GameObject.h
    include/Gameplay/Player.h
    include/Gameplay/Harpoon.h
    include/Gameplay/Ball.h
    include/Gameplay/Booster.h

    include/Render/SFMLOrthogonalLayer.h

    include/UI/StateManager.h
    include/UI/State.h
    include/UI/GamingState.h
    include/UI/HUD.h
    include/UI/MainMenuState.h
    include/UI/GameOverState.h
    include/UI/VictoryState.h
    include/UI/PauseState.h
    include/UI/NextLevelState.h
)

set(PROJECT_SOURCES 

    src/Core/AssetManager.cpp
    src/Core/Game.cpp
    src/Core/World.cpp
    src/Core/Chronometer.cpp
    src/Core/SpawnPool.cpp

    src/Gameplay/Actor.cpp
    src/Gameplay/Player.cpp
    src/Gameplay/Harpoon.cpp
    src/Gameplay/Ball.cpp
    src/Gameplay/Booster.cpp

    src/UI/GamingState.cpp
    src/UI/HUD.cpp
    src/UI/MainMenuState.cpp
    src/UI/GameOverState.cpp
    src/UI/VictoryState.cpp
    src/UI/PauseState.cpp
    src/UI/NextLevelState.cpp

    src/main.cpp
)

set(PROJECT_FILES 
  ${PROJECT_HEADERS} 
  ${PROJECT_SOURCES}
)

include_directories(${PROJECT_NAME} PRIVATE ${tmxlite_INCLUDE_DIR} include)

add_executable(${PROJECT_NAME} ${PROJECT_FILES})

file(COPY ${CMAKE_SOURCE_DIR}/Data DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})


set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT ${PROJECT_NAME})

target_link_libraries(${PROJECT_NAME} PRIVATE sfml-audio sfml-graphics tmxlite)
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

if(WIN32)
    add_custom_command(
        TARGET ${PROJECT_NAME}
        COMMENT "Copy OpenAL DLL"
        PRE_BUILD COMMAND ${CMAKE_COMMAND} -E copy ${SFML_SOURCE_DIR}/extlibs/bin/$<IF:$<EQUAL:${CMAKE_SIZEOF_VOID_P},8>,x64,x86>/openal32.dll $<TARGET_FILE_DIR:${PROJECT_NAME}>
        VERBATIM)
endif()

if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W3)
endif()
