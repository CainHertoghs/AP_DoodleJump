//
// Created by cain on 24/11/24.
//

#include "Sfml.h"

Sfml &Sfml::getInstance() {
    static Sfml instance;
    return instance;
}

void Sfml::createWindow(int width, int height) {
    window.create(sf::VideoMode(width, height), "Doodle Jump", sf::Style::Titlebar);
}
