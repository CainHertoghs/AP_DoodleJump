cmake_minimum_required(VERSION 3.22)
project(DoodleJump)

set(CMAKE_CXX_STANDARD 17)

# Look for SFML >= 2.0, with the specific subcomponents listed below
FIND_PACKAGE(SFML 2 COMPONENTS system window graphics)

set(ENTITY_SOURCES
        src/Entities/EntityModel.cpp
        src/Entities/Bonus.cpp
        src/Entities/BGTile.cpp
        src/Entities/Platform.cpp
        src/Entities/Player.cpp
        src/Entities/Subject.cpp
)

set(GAME_SOURCES
        src/Game/Game.cpp
)

set(TOOLBOX_SOURCES
        src/Toolbox/Random.cpp
        src/Toolbox/Stopwatch.cpp
)

set(WORLD_SOURCES
        src/World/Camera.cpp
        src/World/World.cpp
)

set(SCORE_SOURCES
        src/Score/Score.cpp
)

set(SFML_SOURCES
        src/Sfml/Sfml.cpp
        src/Sfml/Draw.cpp
)

set(VIEW_SOURCES
        src/Views/EntityView.cpp
        src/Views/PlayerView.cpp
        src/Views/PlatformView.cpp
        src/Views/BonusView.cpp
        src/Views/BGTileView.cpp
)

set(FACTORY_SOURCES
        src/Factories/ConcreteEntityFactory.cpp
)

set(SOURCES
        src/main.cpp
        ${ENTITY_SOURCES}
        ${GAME_SOURCES}
        ${TOOLBOX_SOURCES}
        ${WORLD_SOURCES}
        ${SCORE_SOURCES}
        ${SFML_SOURCES}
        ${VIEW_SOURCES}
        ${FACTORY_SOURCES}
)


# Add include dirs for SFML
INCLUDE_DIRECTORIES(${SFML_INCLUDE_DIR})

add_executable(DoodleJump
        ${SOURCES})

# Link target to SFML libs
TARGET_LINK_LIBRARIES(DoodleJump sfml-system sfml-graphics sfml-window)


install(TARGETS DoodleJump
        RUNTIME DESTINATION bin)