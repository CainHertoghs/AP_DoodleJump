//
// Created by cain on 24/11/24.
//

#include "Sfml.h"
#include "../utils.h"

Sfml &Sfml::getInstance() {
    static Sfml instance;
    return instance;
}

void Sfml::createWindow(int width, int height) {
    window.create(sf::VideoMode(width, height), "Doodle Jump", sf::Style::Titlebar | sf::Style::Close);
}

void Sfml::renderScore(const std::string& score, float score_x, float score_y) {
    if (!fontLoaded) {
        if (!font.loadFromFile("../assets/arial.ttf")) {
            throw std::runtime_error("Could not load font");
        }
        fontLoaded = true;
    }

    sf::Text text;
    text.setFont(font);
    text.setString(score);
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::White);
    text.setPosition(score_x, score_y);

    window.draw(text);
}

void Sfml::renderPlayer(float x, float y) {
    std::string playerImage = "../assets/" + Utils::playerImageLeft;

    auto sprite = sf::Sprite();
    sf::Texture texture;
    if (!texture.loadFromFile(playerImage)) {
        throw std::runtime_error("Could not load player image");
    }
    sprite.setTexture(texture);
    sprite.setPosition(x, y);
    window.draw(sprite);
}
