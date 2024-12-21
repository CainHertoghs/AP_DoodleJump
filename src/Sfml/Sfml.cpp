//
// Created by cain on 24/11/24.
//

#include "Sfml.h"
#include "../utils.h"
#include "Draw.h"

Sfml &Sfml::getInstance() {
  static Sfml instance;
  return instance;
}

void Sfml::createWindow(int width, int height) {
  window.create(sf::VideoMode(width, height), "Doodle Jump",
                sf::Style::Titlebar | sf::Style::Close);
}

void Sfml::renderScore(const std::string &score, float score_x, float score_y) {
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
  text.setFillColor(sf::Color::Yellow);
  text.setOutlineColor(sf::Color::Black);
  text.setOutlineThickness(1);
  text.setPosition(score_x, score_y);

  window.draw(text);
}

// TODO: Move to different class
void Sfml::renderPlayer(float x, float y) { draw->drawPlayer(x, y, window); }

// TODO: Move to different class
void Sfml::renderPlatform(float x, float y, PlatformType type) {
  draw->drawPlatform(x, y, type, window);
}

Sfml::Sfml() {
  draw = std::make_unique<Draw>();
  draw->loadTextures();
}

void Sfml::renderBGTile(float x, float y) { draw->drawBGTile(x, y, window); }

void Sfml::renderBonus(float x, float y, BonusType type) {
  draw->drawBonus(x, y, type, window);
}

void Sfml::renderFps(const std::string &fps) {
    if (!fontLoaded) {
        if (!font.loadFromFile("../assets/arial.ttf")) {
            throw std::runtime_error("Could not load font");
        }
        fontLoaded = true;
    }

    sf::Text text;
    text.setFont(font);
    text.setString(fps);
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Yellow);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(1);
    text.setPosition(330, 20);

    window.draw(text);
}
