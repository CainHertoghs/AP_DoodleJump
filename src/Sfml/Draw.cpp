//
// Created by cain on 13/12/24.
//

#include "Draw.h"
#include "../utils.h"

void Draw::loadTextures() {
    // Load player textures
    std::unique_ptr<sf::Texture> playerTexture1 = std::make_unique<sf::Texture>();
    playerTexture1->loadFromFile("../assets/" + Utils::playerImageLeft);
    playerTextures[Utils::playerImageLeft] = std::move(playerTexture1);

    // Load platform textures
    std::unique_ptr<sf::Texture> platformTexture1 = std::make_unique<sf::Texture>();
    platformTexture1->loadFromFile("../assets/" + Utils::greenPlatformImage);
    platformTextures[Utils::greenPlatformImage] = std::move(platformTexture1);
}

void Draw::drawPlayer(float x, float y, sf::RenderWindow &window) {
    if (playerSprite == nullptr) {
        playerSprite = std::make_unique<sf::Sprite>();
        playerSprite->setTexture(*playerTextures[Utils::playerImageLeft]);
    }

    playerSprite->setPosition(x, y);
    window.draw(*playerSprite);
}

void Draw::drawPlatform(float x, float y, PlatformType type, sf::RenderWindow &window) {
    if (platformSprite == nullptr) {
        platformSprite = std::make_unique<sf::Sprite>();
    }
    switch (type) {
        case PlatformType::STATIC:
            platformSprite->setTexture(*platformTextures[Utils::greenPlatformImage]);
            break;
        case PlatformType::HORIZONTAL:
            platformSprite->setTexture(*platformTextures[Utils::bluePlatformImage]);
            break;
        case PlatformType::VERTICAL:
            platformSprite->setTexture(*platformTextures[Utils::yellowPlatformImage]);
            break;
        case PlatformType::TEMPORARY:
            platformSprite->setTexture(*platformTextures[Utils::whitePlatformImage]);
            break;
    }
    platformSprite->setPosition(x, y);
    window.draw(*platformSprite);
}
