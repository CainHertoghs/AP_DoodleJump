//
// Created by cain on 24/11/24.
//

#include "Game.h"
#include "../Factories/ConcreteEntityFactory.h"
#include "../Score/Score.h"
#include "../Toolbox/Stopwatch.h"
#include "../Views/BGTileView.h"
#include "../Views/BonusView.h"
#include "../Views/PlatformView.h"
#include "../Views/PlayerView.h"
#include <iostream>

Game &Game::getInstance() {
  static Game instance;
  return instance;
}

void Game::run() {
  // Make sure the stopwatch is reset
  Stopwatch::getInstance().reset();

  // Calculate the minimum frame time
  const double minimumFrameTime = 1000000000.0 / Utils::fps;

  // Set up the error handling
  std::string errorMessage;
  std::string warningMessage;

  // Set up the window
  sfml = std::make_unique<Sfml>();
  try {
    sfml->loadTextures();
  } catch (const std::runtime_error &e) {
    // Error loading the textures. Game cannot run
    errorMessage = e.what();
  }
  sfml->createWindow(Utils::windowWidth, Utils::windowHeight);

  // Set up the score
  score = std::make_shared<Score>();
  score->reset();
  try {
    score->loadHighScore();
  } catch (const std::runtime_error &e) {
    // Error loading the high score, show a warning. Game can still run
    warningMessage = e.what();
  }

  // Set up the world
  world = std::make_unique<World>();
  world->attachScore(score);
  world->setFactory(std::make_unique<ConcreteEntityFactory>());
  world->createWorld();

  // Check for errors and warnings
  if (!errorMessage.empty()) {
    sfml->window.close();
    sfml->displayError(errorMessage);
    while (sfml->errorWindow.isOpen()) {
      sf::Event event{};
      while (sfml->errorWindow.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
          sfml->errorWindow.close();
          return;
        }
      }
    }
  }

  // Check for warnings
  if (!warningMessage.empty()) {
    sfml->displayWarning(warningMessage);
    while (sfml->warningWindow.isOpen()) {
      sf::Event event{};
      while (sfml->warningWindow.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
          sfml->warningWindow.close();
        }
      }
    }
  }

  // Game loop
  while (sfml->window.isOpen()) {
    // Check if the frame time is less than the minimum frame time, busy wait.
    if (static_cast<double>(Stopwatch::getInstance()
                                .getDuration<std::chrono::nanoseconds>()
                                .count()) <= minimumFrameTime) {
      continue;
    }

    // Get the elapsed time and reset the stopwatch
    auto elapsedTime =
        Stopwatch::getInstance().getDuration<std::chrono::nanoseconds>();
    Stopwatch::getInstance().reset();

    // Handle events
    sf::Event event{};
    while (sfml->window.pollEvent(event)) {
      handleEvent(event);
    }

    // Update the world, given the elapsed time
    world->update(static_cast<double>(elapsedTime.count()) / 1000000000.0);

    // Make sure there are no views that will never get updated
    removeObsoleteViews();

    // Render the entities using the views
    sfml->window.clear();

    for (const auto &bgTile : bgTiles) {
      sfml->renderBGTile(static_cast<float>(bgTile->getX()),
                         static_cast<float>(bgTile->getY()));
    }

    for (const auto &platform : platforms) {
      sfml->renderPlatform(static_cast<float>(platform->getX()),
                           static_cast<float>(platform->getY()),
                           platform->getType());
    }

    for (const auto &bonus : bonuses) {
      sfml->renderBonus(static_cast<float>(bonus->getX()),
                        static_cast<float>(bonus->getY()), bonus->getType());
    }

    // Render the score
    sfml->renderText("Score: " +
                         std::to_string(static_cast<int>(score->getScore())),
                     Utils::score_x, Utils::score_y);

    // Render the high score
    sfml->renderText(
        "Highscore: " + std::to_string(static_cast<int>(score->getHighScore())),
        Utils::highScore_x, Utils::highScore_y);

    // Render the FPS
    sfml->renderText(
        "FPS: " +
            std::to_string(static_cast<int>(
                               1.0 / (static_cast<double>(elapsedTime.count()) /
                                      1000000000.0)) +
                           1),
        330, 10);

    // Render the player as last to make sure it's on top
    if (player) {
      sfml->renderPlayer(static_cast<float>(player->getX()),
                         static_cast<float>(player->getY()));
    } else {
      std::cout << "Player is not set" << std::endl;
    }

    sfml->window.display();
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

  // Iterate through the bgTiles vector using an iterator
  for (auto it = bgTiles.begin(); it != bgTiles.end();) {
    if (*it == nullptr) {
      it = bgTiles.erase(
          it); // Erase the view from the vector and update the iterator
    } else if ((*it)->hasNoPurpose()) {
      it = bgTiles.erase(
          it); // Erase the view from the vector and update the iterator
    } else {
      ++it; // Continue to the next bgTile if it's not obsolete
    }
  }
}

void Game::handleEvent(sf::Event event) {
  if (event.type == sf::Event::Closed) {
      sfml->window.close(); // Close the window if the close button is pressed
      try {
    score->saveHighScore();
    } catch (const std::runtime_error &e) {
          sfml->displayWarning(e.what());
          while (sfml->warningWindow.isOpen()) {
              sf::Event event{};
              while (sfml->warningWindow.pollEvent(event)) {
                  if (event.type == sf::Event::Closed) {
                      sfml->warningWindow.close();
                  }
              }
          }
      }
  }
  if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Left ||
        event.key.code == sf::Keyboard::A) {
      // Go to the left
      leftReleased = false;
      left = true;
      right = false;
    } else if (event.key.code == sf::Keyboard::Right ||
               event.key.code == sf::Keyboard::D) {
      // Go to the right
      rightReleased = false;
      right = true;
      left = false;
    }
  }

  if (event.type == sf::Event::KeyReleased) {
    if (event.key.code == sf::Keyboard::Left ||
        event.key.code == sf::Keyboard::A) {
      // Stop going to the left
      leftReleased = true;
      left = false;
      if (rightReleased) {
        world->stopHorizontalMovement(); // No keys are pressed
      } else {
        right = true; // Right key is still pressed, move to the right
      }
    } else if (event.key.code == sf::Keyboard::Right ||
               event.key.code == sf::Keyboard::D) {
      rightReleased = true;
      right = false;
      if (leftReleased) {
        world->stopHorizontalMovement(); // No keys are pressed
      } else {
        left = true; // Left key is still pressed, move to the left
      }
    }
  }

  // Move the player
  if (left) {
    world->movePlayerLeft();
  } else if (right) {
    world->movePlayerRight();
  }
}
