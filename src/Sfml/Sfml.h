//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SFML_H
#define DOODLEJUMP_SFML_H

/**
 * @file Sfml.h
 * @brief The header file for the Sfml class
 */

#include "../Enums/Enums.h"
#include "Draw.h"
#include <SFML/Graphics.hpp>
#include <memory>

class Draw;

/**
 * @class Sfml
 * @brief Class used to render the game using SFML
 */
class Sfml {
public:
  /**
   * @brief Create a window
   * @param width The width of the window
   * @param height The height of the window
   */
  void createWindow(int width, int height);

  /**
   * @brief Render text. Used for rendering score, high score and fps
   * @param strToRender The text to render
   * @param text_x The x position of the text
   * @param text_y The y position of the text
   */
  void renderText(const std::string &strToRender, float text_x, float text_y);

  /**
   * @brief The window to render the game
   */
  sf::RenderWindow window;

    /**
     * @brief The window to render errors
     */
  sf::RenderWindow errorWindow;

    /**
     * @brief The window to render warnings
     */
  sf::RenderWindow warningWindow;

    /**
     * @brief Display the error window
     * @param errorMessage The error message to display
     */
  void displayError(const std::string &errorMessage);

    /**
     * @brief Display the warning window
     * @param warningMessage The warning message to display
     */
  void displayWarning(const std::string &warningMessage);

    /**
     * @brief Render the player
     * @param x The x position of the player
     * @param y The y position of the player
     */
  void renderPlayer(float x, float y);

    /**
     * @brief Render the platform
     * @param x The x position of the platform
     * @param y The y position of the platform
     * @param type The type of the platform
     */
  void renderPlatform(float x, float y, PlatformType type);

    /**
     * @brief Render the background tile
     * @param x The x position of the background tile
     * @param y The y position of the background tile
     */
  void renderBGTile(float x, float y);

    /**
     * @brief Render the bonus
     * @param x The x position of the bonus
     * @param y The y position of the bonus
     * @param type The type of the bonus
     */
  void renderBonus(float x, float y, BonusType type);

    /**
     * @brief Make the draw class load the textures
     */
  void loadTextures();

    /**
     * @brief The constructor for the Sfml class. Makes the draw object
     */
  Sfml();

    /**
     * @brief The destructor for the Sfml class
     */
  ~Sfml() = default;

private:
    /**
     * @brief The font to render text
     */
  sf::Font font;

    /**
     * @brief Boolean to check if the font is loaded
     */
  bool fontLoaded = false;

    /**
     * @brief The draw object to draw the entities
     */
  std::unique_ptr<Draw> draw;
};

#endif // DOODLEJUMP_SFML_H
