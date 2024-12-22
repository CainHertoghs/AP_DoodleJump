//
// Created by cain on 24/11/24.
//

#include "Sfml.h"
#include "../utils.h"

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

void Sfml::loadTextures() {
    draw->loadTextures();
}

void Sfml::displayError(const std::string &errorMessage) {
    errorWindow.create(sf::VideoMode(errorMessage.size() * 12, 200), "Error", sf::Style::Titlebar | sf::Style::Close);
    errorWindow.setFramerateLimit(60);

    if (!fontLoaded) {
        if (!font.loadFromFile("../assets/arial.ttf")) {
            throw std::runtime_error("Could not load font, when displaying error");
        }
        fontLoaded = true;
    }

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
    warningWindow.create(sf::VideoMode(warningMessage.size() * 12, 200), "Warning", sf::Style::Titlebar | sf::Style::Close);
    warningWindow.setFramerateLimit(60);

    if (!fontLoaded) {
        if (!font.loadFromFile("../assets/arial.ttf")) {
            throw std::runtime_error("Could not load font, when displaying warning");
        }
        fontLoaded = true;
    }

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
