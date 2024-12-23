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
  std::unique_ptr<sf::Texture> platformTexture1 =
      std::make_unique<sf::Texture>();
  platformTexture1->loadFromFile("../assets/" + Utils::greenPlatformImage);
  platformTextures[Utils::greenPlatformImage] = std::move(platformTexture1);

  std::unique_ptr<sf::Texture> platformTexture2 =
      std::make_unique<sf::Texture>();
  platformTexture2->loadFromFile("../assets/" + Utils::bluePlatformImage);
  platformTextures[Utils::bluePlatformImage] = std::move(platformTexture2);

  std::unique_ptr<sf::Texture> platformTexture3 =
      std::make_unique<sf::Texture>();
  platformTexture3->loadFromFile("../assets/" + Utils::yellowPlatformImage);
  platformTextures[Utils::yellowPlatformImage] = std::move(platformTexture3);

  std::unique_ptr<sf::Texture> platformTexture4 =
      std::make_unique<sf::Texture>();
  platformTexture4->loadFromFile("../assets/" + Utils::whitePlatformImage);
  platformTextures[Utils::whitePlatformImage] = std::move(platformTexture4);

  // Load bgTile textures
  std::unique_ptr<sf::Texture> bgTileTexture = std::make_unique<sf::Texture>();
  bgTileTexture->loadFromFile("../assets/" + Utils::bgTileImage);
  bgTileTextures[Utils::bgTileImage] = std::move(bgTileTexture);
  bgTileTextures[Utils::bgTileImage]->setSmooth(true);

  // Load bonus textures
  std::unique_ptr<sf::Texture> bonusTexture = std::make_unique<sf::Texture>();
  bonusTexture->loadFromFile("../assets/" + Utils::springImage);
  bonusTextures[Utils::springImage] = std::move(bonusTexture);

  std::unique_ptr<sf::Texture> bonusTexture2 = std::make_unique<sf::Texture>();
  bonusTexture2->loadFromFile("../assets/" + Utils::jetpackImage);
  bonusTextures[Utils::jetpackImage] = std::move(bonusTexture2);
}

void Draw::drawPlayer(float x, float y, sf::RenderWindow &window) {
  if (playerSprite == nullptr) {
      // Make the player sprite and set the texture
    playerSprite = std::make_unique<sf::Sprite>();
    playerSprite->setTexture(*playerTextures[Utils::playerImageLeft]);
    playerSprite->setTextureRect(
        sf::IntRect(0, 0, Utils::playerWidth, Utils::playerHeight));
  }

  // draw the player
  playerSprite->setPosition(x, y);
  window.draw(*playerSprite);
}

void Draw::drawPlatform(float x, float y, PlatformType type,
                        sf::RenderWindow &window) {
  if (platformSprite == nullptr) {
      // Make the platform sprite
    platformSprite = std::make_unique<sf::Sprite>();
  }

  // Set the texture based on the platform type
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

  // Get the original texture size
  sf::Vector2u textureSize = platformSprite->getTexture()->getSize();

  // Calculate scale factors
  float scaleX = Utils::platformwidth / textureSize.x;
  float scaleY = Utils::platformheight / textureSize.y;

  // Apply the scale
  platformSprite->setScale(scaleX, scaleY);
  platformSprite->setPosition(x, y);
  window.draw(*platformSprite);
}

void Draw::drawBGTile(float x, float y, sf::RenderWindow &window) {
  if (bgTileSprite == nullptr) {
    bgTileSprite = std::make_unique<sf::Sprite>();
    bgTileSprite->setTexture(*bgTileTextures[Utils::bgTileImage]);
    // Get the original texture size
    sf::Vector2u textureSize = bgTileSprite->getTexture()->getSize();

    // Calculate scale factors
    float scaleX = (float)Utils::windowWidth / textureSize.x;
    float scaleY = (float)Utils::bgTileHeight / textureSize.y;

    // Apply the scale
    bgTileSprite->setScale(scaleX, scaleY);
  }

  bgTileSprite->setPosition(x, y);
  window.draw(*bgTileSprite);
}

void Draw::drawBonus(float x, float y, BonusType type,
                     sf::RenderWindow &window) {
  switch (type) {
  case BonusType::SPRING:
    if (springSprite == nullptr) {
      springSprite = std::make_unique<sf::Sprite>();
      springSprite->setTexture(*bonusTextures[Utils::springImage]);
    }
    springSprite->setPosition(x, y);
    window.draw(*springSprite);
    break;
  case BonusType::JETPACK:
    if (jetpackSprite == nullptr) {
      jetpackSprite = std::make_unique<sf::Sprite>();
      jetpackSprite->setTexture(*bonusTextures[Utils::jetpackImage]);
    }
    jetpackSprite->setPosition(x, y);
    window.draw(*jetpackSprite);
    break;
  }
}
