cmake_minimum_required(VERSION 3.22)
project(DoodleJump)

set(CMAKE_CXX_STANDARD 17)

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
        src/Views/PlatformView.cpp
        src/Views/BonusView.cpp
        src/Views/BGTileView.cpp
)

set(FACTORY_SOURCES
        src/Factories/ConcreteEntityFactory.cpp
)

set (LOGIC_SOURCES
        ${ENTITY_SOURCES}
        ${WORLD_SOURCES}
        ${TOOLBOX_SOURCES}
        ${SCORE_SOURCES}
)

set(REPRESENTATION_SOURCES
        ${GAME_SOURCES}
        ${SFML_SOURCES}
        ${VIEW_SOURCES}
        ${FACTORY_SOURCES}
        src/main.cpp
)

# Add the GameLogic library
add_library(GameLogic STATIC ${LOGIC_SOURCES})

# Include headers for GameLogic
target_include_directories(GameLogic PUBLIC src)

# Look for SFML >= 2.0, with the specific subcomponents listed below
find_package(SFML 2 COMPONENTS system window graphics REQUIRED)

# Add the main executable
add_executable(DoodleJump ${REPRESENTATION_SOURCES})

# Link GameLogic and SFML to the executable
target_link_libraries(DoodleJump PRIVATE GameLogic sfml-system sfml-graphics sfml-window)

# Install rules for the executable and library
install(TARGETS DoodleJump
        RUNTIME DESTINATION bin)
install(TARGETS GameLogic
        ARCHIVE DESTINATION lib)