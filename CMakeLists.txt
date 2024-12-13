cmake_minimum_required(VERSION 3.22)
project(DoodleJump)

set(CMAKE_CXX_STANDARD 17)

# Look for SFML >= 2.0, with the specific subcomponents listed below
FIND_PACKAGE(SFML 2 COMPONENTS system window graphics)

set(SOURCES
        src/main.cpp
        src/Entities/EntityModel.cpp
        src/Entities/EntityModel.h
        src/Entities/Bonus.cpp
        src/Entities/Bonus.h
        src/Entities/BGTile.cpp
        src/Entities/BGTile.h
        src/Entities/Platform.cpp
        src/Entities/Platform.h
        src/Entities/Player.cpp
        src/Entities/Player.h
        src/Entities/Subject.cpp
        src/Entities/Subject.h
        src/Game/Game.cpp
        src/Game/Game.h
        src/Toolbox/Random.cpp
        src/Toolbox/Random.h
        src/Toolbox/Stopwatch.cpp
        src/Toolbox/Stopwatch.h
        src/World/Camera.cpp
        src/World/Camera.h
        src/World/World.cpp
        src/World/World.h
        src/Score/Score.cpp
        src/Score/Score.h
        src/Sfml/Sfml.cpp
        src/Sfml/Sfml.h
        src/Score/Observer.h
        src/Factories/EntityFactory.h
        src/Factories/ConcreteEntityFactory.cpp
        src/Factories/ConcreteEntityFactory.h
        src/Views/EntityView.cpp
        src/Views/EntityView.h
        src/Views/PlayerView.cpp
        src/Views/PlayerView.h
        src/Views/PlatformView.cpp
        src/Views/PlatformView.h
        src/Views/BonusView.cpp
        src/Views/BonusView.h
        src/Views/BGTileView.cpp
        src/Views/BGTileView.h
        src/Sfml/Draw.cpp
        src/Sfml/Draw.h
)

# Add include dirs for SFML
INCLUDE_DIRECTORIES(${SFML_INCLUDE_DIR})

add_executable(DoodleJump
        ${SOURCES})

# Link target to SFML libs
TARGET_LINK_LIBRARIES(DoodleJump sfml-system sfml-graphics sfml-window)


install(TARGETS DoodleJump
        RUNTIME DESTINATION bin)