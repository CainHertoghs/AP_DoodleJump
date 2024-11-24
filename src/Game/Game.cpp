//
// Created by cain on 24/11/24.
//

#include "Game.h"
#include "../Sfml/Sfml.h"
#include "../utils.h"

Game &Game::getInstance() {
    static Game instance;
    return instance;
}

void Game::run() {
    Sfml& sfml = Sfml::getInstance();
    sfml.createWindow(Utils::windowWidth, Utils::windowHeight);

    // TODO: Implement the game loop
    // TODO: Make a gameController class to handle events
    while (sfml.window.isOpen()) {
        sf::Event event{};
        while (sfml.window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                sfml.window.close();
            }
        }

        sfml.window.clear();
        sfml.window.display();
    }
}
