//
// Created by cain on 24/11/24.
//

#include "Sfml.h"
#include "../utils.h"

void Sfml::createWindow(int width, int height) {
  window.create(sf::VideoMode(width, height), "Doodle Jump",
                sf::Style::Titlebar | sf::Style::Close);
}

void Sfml::renderText(const std::string &strToRender, float text_x,
                      float text_y) {
  // Check if the font is loaded
  if (!fontLoaded) {
    if (!font.loadFromFile("../assets/arial.ttf")) {
      // Without a font, we can't give error on the screen, so crash the program
      throw std::runtime_error("Could not load font");
    }
    fontLoaded = true;
  }

  // Render the score
  sf::Text text;
  text.setFont(font);
  text.setString(strToRender);
  text.setCharacterSize(24);
  text.setFillColor(sf::Color::Yellow);
  text.setOutlineColor(sf::Color::Black);
  text.setOutlineThickness(1);
  text.setPosition(text_x, text_y);

  window.draw(text);
}

void Sfml::renderPlayer(float x, float y) { draw->drawPlayer(x, y, window); }

void Sfml::renderPlatform(float x, float y, PlatformType type) {
  draw->drawPlatform(x, y, type, window);
}

Sfml::Sfml() { draw = std::make_unique<Draw>(); }

void Sfml::renderBGTile(float x, float y) { draw->drawBGTile(x, y, window); }

void Sfml::renderBonus(float x, float y, BonusType type) {
  draw->drawBonus(x, y, type, window);
}

void Sfml::loadTextures() { draw->loadTextures(); }

void Sfml::displayError(const std::string &errorMessage) {
  // create an error window
  errorWindow.create(sf::VideoMode(errorMessage.size() * 14, 200), "Error",
                     sf::Style::Titlebar | sf::Style::Close);

  // Check if the font is loaded
  if (!fontLoaded) {
    if (!font.loadFromFile("../assets/arial.ttf")) {
      throw std::runtime_error("Could not load font, when displaying error");
    }
    fontLoaded = true;
  }

  // Render the error message
  sf::Text text;
  text.setFont(font);
  text.setString(errorMessage);
  text.setCharacterSize(24);
  text.setFillColor(sf::Color::Red);
  text.setOutlineColor(sf::Color::Black);
  text.setOutlineThickness(1);
  text.setPosition(10, 10);

  errorWindow.draw(text);
  errorWindow.display();
}

void Sfml::displayWarning(const std::string &warningMessage) {
  // create a warning window
  warningWindow.create(sf::VideoMode(warningMessage.size() * 14, 200),
                       "Warning", sf::Style::Titlebar | sf::Style::Close);

  // Check if the font is loaded
  if (!fontLoaded) {
    if (!font.loadFromFile("../assets/arial.ttf")) {
      throw std::runtime_error("Could not load font, when displaying warning");
    }
    fontLoaded = true;
  }

  // Render the warning message
  sf::Text text;
  text.setFont(font);
  text.setString(warningMessage);
  text.setCharacterSize(24);
  text.setFillColor(sf::Color::Yellow);
  text.setOutlineColor(sf::Color::Black);
  text.setOutlineThickness(1);
  text.setPosition(10, 10);

  warningWindow.draw(text);
  warningWindow.display();
}
