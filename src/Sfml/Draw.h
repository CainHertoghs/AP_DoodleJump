//
// Created by cain on 13/12/24.
//

#ifndef DOODLEJUMP_DRAW_H
#define DOODLEJUMP_DRAW_H

/**
 * @file Draw.h
 * @brief The header file for the Draw class
 */

#include "../Enums/Enums.h"
#include "SFML/Graphics.hpp"
#include <memory>
#include <string>
#include <unordered_map>

/**
 * @class Draw
 * @brief Class that handles the drawing of entities
 */
class Draw {
private:
    /**
     * @brief The textures of the player (Without animation this is just one texture)
     */
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> playerTextures;

    /**
     * @brief The textures of the platforms
     */
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>>
      platformTextures;

    /**
     * @brief The textures of the background tiles
     */
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> bgTileTextures;

    /**
     * @brief The textures of the bonuses
     */
  std::unordered_map<std::string, std::unique_ptr<sf::Texture>> bonusTextures;

    /**
     * @brief The sprite of the player
     */
  std::unique_ptr<sf::Sprite> playerSprite;

    /**
     * @brief The sprite for platforms
     */
  std::unique_ptr<sf::Sprite> platformSprite;

    /**
     * @brief The sprite for background tiles
     */
  std::unique_ptr<sf::Sprite> bgTileSprite;

    /**
     * @brief The sprite for jetpacks
     */
  std::unique_ptr<sf::Sprite> jetpackSprite;

    /**
     * @brief The sprite for springs
     */
  std::unique_ptr<sf::Sprite> springSprite;

public:
    /**
     * @brief Load the textures for the entities
     */
  void loadTextures();

    /**
     * @brief Draw the player
     * @param x The x coordinate of the player
     * @param y The y coordinate of the player
     * @param window The window to draw the player on
     */
  void drawPlayer(float x, float y, sf::RenderWindow &window);

    /**
     * @brief Draw a platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     * @param type The type of the platform
     * @param window The window to draw the platform on
     */
  void drawPlatform(float x, float y, PlatformType type,
                    sf::RenderWindow &window);

    /**
     * @brief Draw a background tile
     * @param x
     * @param y
     * @param window
     */
  void drawBGTile(float x, float y, sf::RenderWindow &window);

    /**
     * @brief Draw a bonus
     * @param x The x coordinate of the bonus
     * @param y The y coordinate of the bonus
     * @param type The type of the bonus
     * @param window The window to draw the bonus on
     */
  void drawBonus(float x, float y, BonusType type, sf::RenderWindow &window);
};

#endif // DOODLEJUMP_DRAW_H
