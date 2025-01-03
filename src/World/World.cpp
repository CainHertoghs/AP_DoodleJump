//
// Created by cain on 24/11/24.
//

#include "World.h"
#include "../Entities/Bonus.h"
#include "../Score/Score.h"
#include "../Toolbox/Random.h"
#include <algorithm>
#include <thread>

void World::createWorld() {
    // Create the player
    player = factory->createPlayer();

  // Create the first platform so the player can start the game
  platforms.push_back(factory->createPlatform(
      Utils::platformStartX, Utils::platformStartY, PlatformType::STATIC));
  platforms.front()->attach(score);
  height = Utils::platformStartY;

  // Calculate the number of platforms that should be created and create them
  int offscreenPlatformCount = static_cast<int>(
      std::round(Utils::startPlatformCount *
                 (Utils::playerJumpHeight /
                  (Utils::windowHeight + Utils::playerJumpHeight))));
  startPlatformCount = Utils::startPlatformCount + offscreenPlatformCount;
  platformCount = startPlatformCount;
  minPlatformCount =
      static_cast<int>(std::round(
          ((height + Utils::playerJumpHeight) / Utils::playerJumpHeight))) +
      1;
  if (platformCount < minPlatformCount) {
    platformCount = minPlatformCount;
  }
  makePlatforms(platformCount);

  // Create the background tiles and one row above the screen
  for (int i = -1; i < Utils::windowHeight / Utils::bgTileHeight; i++) {
    for (int j = 0; j < Utils::windowWidth / Utils::bgTileWidth; j++) {
      bgTiles.push_back(factory->createBGTile(j * Utils::bgTileWidth,
                                              i * Utils::bgTileHeight));
    }
  }
}

World::World() {
  // Create the factory, player and camera
  camera = std::make_unique<Camera>();
  score = std::make_shared<Score>();
}

void World::update(double elapsedTime) {
  // Check if the player is colliding with a platform and if so, jump
  for (const auto &platform : platforms) {
    if (player->getHitBox().isColliding(platform->getHitBox()) &&
        player->isFalling() &&
        player->getHitBox().bottom < platform->getHitBox().bottom) {
      // Check if the platform has a bonus and if so, use it if the player is
      // colliding with the bonus
      if (platform->hasBonusOnPlatform()) {
        if (player->getHitBox().isColliding(
                platform->getBonus()->getHitBox()) &&
            !player->usingBoost()) {
          switch (platform->getBonus()->getBonusType()) {
          case BonusType::SPRING:
            player->useBoost(BonusType::SPRING);
            player->jump();
            player->setCoordinates(
                player->getX(),
                platform->getHitBox().top -
                    player->getHeight()); // Set player on top of the platform
            platform->jumpedOn();
            break;
          case BonusType::JETPACK:
            player->setNotJumping();
            player->useBoost(BonusType::JETPACK);
            break;
          }
          platform->getBonus()->bonusUsed();
          platform->getBonus()->setObsolete();
          platform->jumpedOn();
        }
      } else {
        // If the platform has no bonus, just jump
        player->jump();
        player->setCoordinates(player->getX(),
                               platform->getHitBox().top - player->getHeight());
        platform->jumpedOn();
      }
    }
    // update the platform even if the player is not colliding with it
    platform->update(elapsedTime);
  }

  // Remove platforms that are offscreen or obsolete
  for (size_t i = 0; i < platforms.size();) {
    if (platforms[i]->isObsoletePlatform()) {
      platforms[i]->removeViews();
      platforms[i]->detach(score);
      platforms.erase(platforms.begin() + i);
    } else {
      i++;
    }
  }

  // If background tiles are offscreen, move them up
  for (auto &bgTile : bgTiles) {
    if (bgTile->isUnderScreen()) {
      bgTile->setCoordinates(bgTile->getX(), bgTile->getY() -
                                                 Utils::windowHeight -
                                                 Utils::bgTileHeight);
    }
  }

  // If bonuses are offscreen or obsolete, remove them
  for (size_t i = 0; i < bonuses.size();) {
    if (bonuses[i]->isUnderScreen() || bonuses[i]->isObsolete()) {
      bonuses[i]->removeViews();
      bonuses[i]->detach(score);
      bonuses.erase(bonuses.begin() + i);
    } else {
      i++;
    }
  }

  // Update the background tiles and bonuses
  for (const auto &bgTile : bgTiles) {
    bgTile->update(elapsedTime);
  }

  // Update the bonuses
  for (const auto &bonus : bonuses) {
    bonus->update(elapsedTime);
  }

  // Update the player
  player->update(elapsedTime);
  if (player->isUnderScreen()) {
    // If the player is offscreen, reset the game
    reset();
  } else {
    // Check if the player moved above the camera, move objects down so the
    // camera seems to move up
    double deltaY = camera->getDeltaY(
        player->getY()); // The amount the player moved above the camera, if it
                         // moved above camera
    if (deltaY > 0) {
      if (platforms.size() < platformCount &&
          height > -Utils::playerJumpHeight) {
        makePlatforms(platformCount - static_cast<int>(platforms.size()));
      }
      height += deltaY;
      for (auto &platform : platforms) {
        platform->setCoordinates(platform->getX(), platform->getY() + deltaY);
      }
      for (auto &bgTile : bgTiles) {
        bgTile->setCoordinates(bgTile->getX(), bgTile->getY() + deltaY);
      }
      player->setCoordinates(player->getX(), player->getY() + deltaY);
      for (auto &bonus : bonuses) {
        bonus->setCoordinates(bonus->getX(), bonus->getY() + deltaY);
      }
    }
  }
  setDifficulty(static_cast<int>(score->getScore()));
}

void World::movePlayerLeft() { player->moveLeft(); }

void World::movePlayerRight() { player->moveRight(); }

void World::stopHorizontalMovement() { player->stopHorizontalMovement(); }

void World::makePlatforms(int amount) {
  // Calculate the average distance between platforms
  double averageDistance = (Utils::playerJumpHeight + height) / amount;
  if (averageDistance < Utils::platformHeight) {
    // Platforms are too close to each other, don't create any new platforms
    return;
  }

  // Calculate the margin for the average distance
  double margin = averageDistance * 0.1;
  if (averageDistance + margin > Utils::playerJumpHeight) {
    // Margin could make jumps impossible, set margin to 0 and average distance
    // to player jump height
    averageDistance = Utils::playerJumpHeight;
    margin = 0;
  }

  // Create the platforms
  for (int i = 0; i < amount; i++) {
    // Calculate the position and type of the next platform
    double nextPlatformYDelta = Random::getInstance().randNumber(
        averageDistance - margin, averageDistance + margin);
    double nextPlatformX = Random::getInstance().randNumber(
        0.0, Utils::windowWidth - Utils::platformWidth);
    auto type = Random::getInstance().selectWithChance<PlatformType>(
        platformTypeChances);

    // Create the platform
    platforms.push_back(factory->createPlatform(
        nextPlatformX, height - nextPlatformYDelta, type));
    platforms.back()->attach(score);
    height -= nextPlatformYDelta; // Update the height, because the platform is
                                  // created above the current height

    // Add bonus if chance is met
    if (Random::getInstance().randNumber(0, 100) < bonusChance) {
      // Select a random bonus type
      auto bonusType = Random::getInstance().selectWithChance<BonusType>(
          {{BonusType::SPRING, 50}, {BonusType::JETPACK, 50}});

      // Get the position for the bonus
      double bonusX;
      double bonusY;
      switch (bonusType) {
      case BonusType::SPRING:
        bonusX = Random::getInstance().randNumber(platforms.back()->getX(),
                                                  platforms.back()->getX() +
                                                      Utils::platformWidth -
                                                      Utils::springWidth);
        bonusY = platforms.back()->getY() - Utils::springHeight;
        break;
      case BonusType::JETPACK:
        bonusX = Random::getInstance().randNumber(platforms.back()->getX(),
                                                  platforms.back()->getX() +
                                                      Utils::platformWidth -
                                                      Utils::jetpackWidth);
        bonusY = platforms.back()->getY() - Utils::jetpackHeight;
        break;
      }
      // Create the bonus
      bonuses.push_back(factory->createBonus(bonusX, bonusY, bonusType));
      bonuses.back()->attach(score);
      platforms[platforms.size() - 1]->setBonus(bonuses.back());
      height -= bonuses[bonuses.size() - 1]
                    ->getHeight(); // Update the height, because the bonus is
                                   // created above the current height
    }
  }
}

void World::attachScore(const std::shared_ptr<Score> &scoreObject) {
  this->score = scoreObject;
  camera->attach(score);
}

void World::reset() {
  // Remove all platforms, bonuses and background tiles and make them notify
  // their views and detach observers
  while (!platforms.empty()) {
    platforms[0]->removeViews();
    platforms[0]->detach(score);
    platforms.erase(platforms.begin());
  }
  while (!bonuses.empty()) {
    bonuses[0]->removeViews();
    bonuses[0]->detach(score);
    bonuses.erase(bonuses.begin());
  }
  while (!bgTiles.empty()) {
    bgTiles[0]->removeViews();
    bgTiles.erase(bgTiles.begin());
  }

  // Reset the player and score, set the height to 0 and create the world again
  height = 0;
  player->reset();
  score->reset();
  platformTypeChances = {{PlatformType::STATIC, 100},
                         {PlatformType::HORIZONTAL, 0},
                         {PlatformType::VERTICAL, 0},
                         {PlatformType::TEMPORARY, 0}};
  bonusChance = 0;
  createWorld();
}

void World::setDifficulty(int currentScore) {
  // Platform count update
  platformCount = startPlatformCount - (int)(currentScore / 500);
  if (platformCount < minPlatformCount) {
    platformCount = minPlatformCount;
  }

  // Platform type chances update
  if (platformTypeChances[PlatformType::STATIC] !=
      Utils::minStaticPlatformChance) {
    platformTypeChances[PlatformType::STATIC] =
        originalChances[PlatformType::STATIC] - (int)(currentScore / 200);
    if (platformTypeChances[PlatformType::STATIC] <
        Utils::minStaticPlatformChance) {
      platformTypeChances[PlatformType::STATIC] =
          Utils::minStaticPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::HORIZONTAL] !=
      Utils::maxHorizontalPlatformChance) {
    platformTypeChances[PlatformType::HORIZONTAL] =
        originalChances[PlatformType::HORIZONTAL] + (int)(currentScore / 200);
    if (platformTypeChances[PlatformType::HORIZONTAL] >
        Utils::maxHorizontalPlatformChance) {
      platformTypeChances[PlatformType::HORIZONTAL] =
          Utils::maxHorizontalPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::VERTICAL] !=
      Utils::maxVerticalPlatformChance) {
    platformTypeChances[PlatformType::VERTICAL] =
        originalChances[PlatformType::VERTICAL] + (int)(currentScore / 500);
    if (platformTypeChances[PlatformType::VERTICAL] >
        Utils::maxVerticalPlatformChance) {
      platformTypeChances[PlatformType::VERTICAL] =
          Utils::maxVerticalPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::TEMPORARY] !=
      Utils::maxTemporaryPlatformChance) {
    platformTypeChances[PlatformType::TEMPORARY] =
        originalChances[PlatformType::TEMPORARY] + (int)(currentScore / 750);
    if (platformTypeChances[PlatformType::TEMPORARY] >
        Utils::maxTemporaryPlatformChance) {
      platformTypeChances[PlatformType::TEMPORARY] =
          Utils::maxTemporaryPlatformChance;
    }
  }

  // Bonus chance update
  if (bonusChance < Utils::maxBonusChance) {
    bonusChance = (int)(currentScore / 100);
  }
}

void World::setFactory(std::unique_ptr<AbstractEntityFactory> factory) {
  this->factory = std::move(factory);
}
