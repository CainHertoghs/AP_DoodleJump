//
// Created by cain on 24/11/24.
//

#include "Game.h"
#include "../Sfml/Sfml.h"
#include "../utils.h"
#include "../Score/Score.h"

Game &Game::getInstance() {
    static Game instance;
    return instance;
}

void Game::run() {
    // Set up the window
    Sfml& sfml = Sfml::getInstance();
    sfml.createWindow(Utils::windowWidth, Utils::windowHeight);

    // Set up the score
    Score& score = Score::getInstance();
    score.reset();


    // TODO: Implement the game loop
    // TODO: Make a gameController class to handle events
    while (sfml.window.isOpen()) {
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

        sfml.window.clear();

        // Render the score
        sfml.renderScore("Score: " + std::to_string(score.getScore()), Utils::score_x, Utils::score_y);

        // Render the high score
        sfml.renderScore("Highscore: " + std::to_string(score.getHighScore()), Utils::highScore_x, Utils::highScore_y);

        sfml.window.display();
    }
}
