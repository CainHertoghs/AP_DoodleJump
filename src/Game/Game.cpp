//
// Created by cain on 24/11/24.
//

#include "Game.h"
#include "../Score/Score.h"
#include "../Sfml/Sfml.h"
#include "../Toolbox/Stopwatch.h"
#include "../Views/BGTileView.h"
#include "../Views/BonusView.h"
#include "../Views/EntityView.h"
#include "../Views/PlatformView.h"
#include "../Views/PlayerView.h"
#include "../World/World.h"
#include "../utils.h"
#include <iostream>

Game &Game::getInstance() {
  static Game instance;
  return instance;
}

void Game::run() {
  Stopwatch::getInstance().reset();

  const double minimumFrameTime = 1000000000.0 / Utils::fps;

  // Set up the window
  Sfml &sfml = Sfml::getInstance();
  sfml.createWindow(Utils::windowWidth, Utils::windowHeight);

  // Set up the score
  std::shared_ptr<Score> score = std::make_shared<Score>();
  score->reset();

  // Set up the world
  World &world = World::getInstance();
  world.attachScore(score);
  world.createWorld();

  bool right = false;
  bool left = false;
  bool rightReleased = true;
  bool leftReleased = true;
  while (sfml.window.isOpen()) {
    //    if (static_cast<double>(Stopwatch::getInstance()
    //                                .getDuration<std::chrono::nanoseconds>()
    //                                .count()) <= minimumFrameTime) {
    //      continue;
    //    }
    auto elapsedTime =
        Stopwatch::getInstance().getDuration<std::chrono::nanoseconds>();
    Stopwatch::getInstance().reset();
    sf::Event event{};
    while (sfml.window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        sfml.window.close();
      }
      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Left) {
          leftReleased = false;
          left = true;
          right = false;
        } else if (event.key.code == sf::Keyboard::Right) {
          rightReleased = false;
          right = true;
          left = false;
        }
      }

      if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Left) {
          leftReleased = true;
          left = false;
          if (rightReleased) {
            world.stopHorizontalMovement();
          } else {
            right = true;
          }
        } else if (event.key.code == sf::Keyboard::Right) {
          rightReleased = true;
          right = false;
          if (leftReleased) {
            world.stopHorizontalMovement();
          } else {
            left = true;
          }
        }
      }

      if (left) {
        world.movePlayerLeft();
      } else if (right) {
        world.movePlayerRight();
      }
    }

    world.update(static_cast<double>(elapsedTime.count()) / 1000000000.0);

    removeObsoleteViews();

    sfml.window.clear();

    for (const auto &bgTile : bgTiles) {
      sfml.renderBGTile(bgTile->getX(), bgTile->getY());
    }

    for (const auto &platform : platforms) {
      sfml.renderPlatform(platform->getX(), platform->getY(),
                          platform->getType());
    }

    for (const auto &bonus : bonuses) {
      sfml.renderBonus(bonus->getX(), bonus->getY(), bonus->getType());
    }

    // Render the score
    sfml.renderScore("Score: " +
                         std::to_string(static_cast<int>(score->getScore())),
                     Utils::score_x, Utils::score_y);

    // Render the high score
    sfml.renderScore(
        "Highscore: " + std::to_string(static_cast<int>(score->getHighScore())),
        Utils::highScore_x, Utils::highScore_y);

    sfml.renderFps(
        "FPS: " +
        std::to_string(
            static_cast<int>(1.0 / (elapsedTime.count() / 1000000000.0)) + 1));

    if (player) {
      sfml.renderPlayer(player->getX(), player->getY());
    } else {
      std::cout << "Player is not set" << std::endl;
    }

    sfml.window.display();
  }
}

void Game::setPlayerView(const std::shared_ptr<PlayerView> &playerView) {
  player = playerView;
}

void Game::addPlatformView(const std::shared_ptr<PlatformView> &platformView) {
  platforms.push_back(platformView);
}

void Game::addBonusView(const std::shared_ptr<BonusView> &bonusView) {
  bonuses.push_back(bonusView);
}

void Game::addBGTileView(const std::shared_ptr<BGTileView> &bgTileView) {
  bgTiles.push_back(bgTileView);
}

void Game::removeObsoleteViews() {
  // Iterate through the platforms vector using an iterator
  for (auto it = platforms.begin(); it != platforms.end();) {
    if (*it == nullptr) {
      it = platforms.erase(
          it); // Erase the view from the vector and update the iterator
    } else if ((*it)->hasNoPurpose()) {
      it = platforms.erase(
          it); // Erase the view from the vector and update the iterator
    } else {
      ++it; // Continue to the next platform if it's not obsolete
    }
  }

  // Iterate through the bonuses vector using an iterator
  for (auto it = bonuses.begin(); it != bonuses.end();) {
    if (*it == nullptr) {
      it = bonuses.erase(
          it); // Erase the view from the vector and update the iterator
    } else if ((*it)->hasNoPurpose()) {
      it = bonuses.erase(
          it); // Erase the view from the vector and update the iterator
    } else {
      ++it; // Continue to the next bonus if it's not obsolete
    }
  }
}
