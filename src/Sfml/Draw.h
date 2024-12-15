//
// Created by cain on 13/12/24.
//

#ifndef DOODLEJUMP_DRAW_H
#define DOODLEJUMP_DRAW_H

#include "../Enums/Enums.h"
#include "SFML/Graphics.hpp"
#include <memory>
#include <string>
#include <unordered_map>

class Draw {
private:
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> playerTextures;
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>>
      platformTextures;
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> bgTileTextures;
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> bonusTextures;
  std::unique_ptr<sf::Sprite> playerSprite;
  std::unique_ptr<sf::Sprite> platformSprite;
  std::unique_ptr<sf::Sprite> bgTileSprite;
    std::unique_ptr<sf::Sprite> jetpackSprite;
    std::unique_ptr<sf::Sprite> springSprite;

public:
  void loadTextures();

  void drawPlayer(float x, float y, sf::RenderWindow &window);

  void drawPlatform(float x, float y, PlatformType type,
                    sf::RenderWindow &window);

  void drawBGTile(float x, float y, sf::RenderWindow &window);

    void drawBonus(float x, float y, BonusType type, sf::RenderWindow &window);
};

#endif // DOODLEJUMP_DRAW_H
