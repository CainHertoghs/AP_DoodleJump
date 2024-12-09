//
// Created by cain on 24/11/24.
//

#include <iostream>
#include "Game.h"
#include "../Sfml/Sfml.h"
#include "../utils.h"
#include "../Score/Score.h"
#include "../World/World.h"
#include "../Toolbox/Stopwatch.h"
#include "../Views/PlayerView.h"

Game &Game::getInstance() {
    static Game instance;
    return instance;
}

void Game::run() {
    Stopwatch::getInstance().reset();

    const double minimumFrameTime = 1000000000.0 / Utils::fps;

    // Set up the window
    Sfml& sfml = Sfml::getInstance();
    sfml.createWindow(Utils::windowWidth, Utils::windowHeight);

    // Set up the score
    Score& score = Score::getInstance();
    score.reset();

    // Set up the world
    World& world = World::getInstance();
    world.createWorld();


    // TODO: Implement the game loop
    // TODO: Make a gameController class to handle events
    while (sfml.window.isOpen()) {
        if (static_cast<double>(Stopwatch::getInstance().getDuration<std::chrono::nanoseconds>().count()) < minimumFrameTime) {
            continue;
        }
        auto elapsedTime = Stopwatch::getInstance().getDuration<std::chrono::nanoseconds>();
        Stopwatch::getInstance().reset();
        sf::Event event{};
        while (sfml.window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                sfml.window.close();
            }
            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Space) {
                    score.increaseScore(1);
                }
            }
        }

        world.update(static_cast<double>(elapsedTime.count())/1000000000.0);

        sfml.window.clear();

        // Render the score
        sfml.renderScore("Score: " + std::to_string(score.getScore()), Utils::score_x, Utils::score_y);

        // Render the high score
        sfml.renderScore("Highscore: " + std::to_string(score.getHighScore()), Utils::highScore_x, Utils::highScore_y);

        if (player) {
            sfml.renderPlayer(player->getX(), player->getY());
        } else {
            std::cout << "Player is not set" << std::endl;
        }

        sfml.window.display();
    }
}

void Game::setPlayerView(const std::shared_ptr<PlayerView> &playerView) {
    player = playerView;
}
