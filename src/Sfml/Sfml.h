//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SFML_H
#define DOODLEJUMP_SFML_H

/**
 * @file Sfml.h
 * @brief The Sfml class
 */

#include "../Enums/Enums.h"
#include <SFML/Graphics.hpp>
#include "Draw.h"
#include <memory>

class Draw;

/**
 * @class Sfml
 * @brief Singleton class for SFML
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
   * @brief Render the score
   * @param score The score as text to render
   * @param score_x The x position of the score
   * @param score_y The y position of the score
   */
  void renderScore(const std::string &score, float score_x, float score_y);

  sf::RenderWindow window;

  sf::RenderWindow errorWindow;

    sf::RenderWindow warningWindow;

    void displayError(const std::string &errorMessage);

    void displayWarning(const std::string &warningMessage);

  void renderPlayer(float x, float y);

  void renderPlatform(float x, float y, PlatformType type);

  void renderBGTile(float x, float y);

  void renderBonus(float x, float y, BonusType type);

  void renderFps(const std::string &fps);

  void loadTextures();

    Sfml();

    ~Sfml() = default;

private:
  sf::Font font;

  bool fontLoaded = false;

  std::unique_ptr<Draw> draw;
};

#endif // DOODLEJUMP_SFML_H
