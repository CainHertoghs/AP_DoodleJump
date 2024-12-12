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

// TODO: Move to different class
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

// TODO: Move to different class
void Sfml::renderPlatform(float x, float y, PlatformType type) {
    std::string platformImage = "../assets/";
    switch (type) {
        case PlatformType::STATIC:
            platformImage += Utils::greenPlatformImage;
            break;
        case PlatformType::HORIZONTAL:
            platformImage += Utils::bluePlatformImage;
            break;
        case PlatformType::VERTICAL:
            platformImage += Utils::yellowPlatformImage;
            break;
        case PlatformType::TEMPORARY:
            platformImage += Utils::redPlatformImage;
            break;
    }
    auto sprite = sf::Sprite();
    sf::Texture texture;
    if (!texture.loadFromFile(platformImage)) {
        throw std::runtime_error("Could not load platform image");
    }
    sprite.setTexture(texture);
    sprite.setPosition(x, y);
    window.draw(sprite);
}
