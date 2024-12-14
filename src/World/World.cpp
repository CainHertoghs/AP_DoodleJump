//
// Created by cain on 24/11/24.
//

#include "World.h"
#include "../Entities/BGTile.h"
#include "../Entities/Bonus.h"
#include "../Entities/Platform.h"
#include "../Entities/Player.h"
#include "../Factories/ConcreteEntityFactory.h"
#include "../Score/Score.h"
#include "../Toolbox/Random.h"
#include "../utils.h"
#include "Camera.h"
#include <algorithm>
#include <thread>

World &World::getInstance() {
  static World instance;
  return instance;
}

void World::createWorld() {
  platforms.push_back(factory->createPlatform(Utils::platformStartX,
                                              Utils::platformStartY, STATIC));
  height = Utils::platformStartY;
  int offscreenPlatformCount =
      static_cast<int>(Utils::startPlatformCount *
                       (Utils::playerJumpHeight /
                        (Utils::windowHeight + Utils::playerJumpHeight)));
  startPlatformCount = Utils::startPlatformCount + offscreenPlatformCount;
  platformCount = startPlatformCount;
  minPlatformCount = static_cast<int>(
      ((height + Utils::playerJumpHeight) / Utils::playerJumpHeight));
  if (platformCount < minPlatformCount) {
    platformCount = minPlatformCount;
  }
  makePlatforms(platformCount);

  for (int i = -1; i < Utils::windowHeight / Utils::tileHeight; i++) {
    for (int j = 0; j < Utils::windowWidth / Utils::tileWidth; j++) {
      BGTile bgTile(Utils::tileWidth, Utils::tileHeight, j * Utils::tileWidth,
                    i * Utils::tileHeight);
      auto bgTileView =
          factory->createBGTile(j * Utils::tileWidth, i * Utils::tileHeight);
      bgTiles.push_back(bgTileView);
    }
  }
}

World::World() {
  factory = std::make_unique<ConcreteEntityFactory>();
  player = factory->createPlayer();
  camera = std::make_unique<Camera>();
}

void World::update(double elapsedTime) {
  for (const auto &platform : platforms) {
    if (player->getHitBox().isColliding(platform->getHitBox()) &&
        player->isFalling() &&
        player->getHitBox().bottom < platform->getHitBox().bottom) {
      player->jump();
      player->setCoordinates(player->getX(),
                             platform->getHitBox().top - player->getHeight());
    }
    platform->update(elapsedTime);
  }

  for (const auto &bgTile : bgTiles) {
    bgTile->update(elapsedTime);
  }

  player->update(elapsedTime);
  if (player->isUnderScreen()) {
    reset();
  } else {
    float deltaY = camera->getDeltaY(player->getY());
    if (deltaY > 0) {
      if (platforms.size() < platformCount &&
          height > -Utils::playerJumpHeight) {
        std::cout << height << std::endl;
        makePlatforms(platformCount - (int)platforms.size());
      }
      height += deltaY;
      score->update((int)deltaY);
      for (size_t i = 0; i < platforms.size();) {
        platforms[i]->setCoordinates(platforms[i]->getX(),
                                     platforms[i]->getY() + deltaY);
        if (platforms[i]->isUnderScreen()) {
          platforms[i]->removeViews();
          platforms.erase(platforms.begin() + i);
        } else {
          ++i;
        }
      }
      player->setCoordinates(player->getX(), player->getY() + deltaY);
      for (auto &bgTile : bgTiles) {
        bgTile->setCoordinates(bgTile->getX(), bgTile->getY() + deltaY);
        if (bgTile->isUnderScreen()) {
          bgTile->setCoordinates(bgTile->getX(), bgTile->getY() -
                                                     Utils::windowHeight -
                                                     Utils::tileHeight);
        }
      }
    }
  }
  setDifficulty(score->getScore());
}

void World::movePlayerLeft() { player->moveLeft(); }

void World::movePlayerRight() { player->moveRight(); }

void World::stopHorizontalMovement() { player->stopHorizontalMovement(); }

void World::makePlatforms(int amount) {
  float averageDistance = (Utils::playerJumpHeight + height) / amount;
  float margin = averageDistance * 0.1;
  float playerJumpHeight = Utils::playerJumpHeight;
  if (averageDistance + margin > Utils::playerJumpHeight) {
    averageDistance = Utils::playerJumpHeight;
    margin = 0;
  }
  for (int i = 0; i < amount; i++) {
    float nextPlatformYDelta = Random::getInstance().randNumber(
        averageDistance - margin, averageDistance + margin);
    float nextPlatformX = Random::getInstance().randNumber(
        0.0f, Utils::windowWidth - Utils::platformwidth);
    platforms.push_back(factory->createPlatform(
        nextPlatformX, height - nextPlatformYDelta, STATIC));
    height -= nextPlatformYDelta;
  }
}

void World::attachScore(const std::shared_ptr<Score> &score) {
  this->score = score;
}

void World::reset() {
  for (size_t i = 0; i < platforms.size();) {
    platforms[i]->removeViews();
    platforms.erase(platforms.begin() + i);
  }
  height = 0;
  player->reset();
  camera->reset();
  score->reset();
  createWorld();
}

void World::setDifficulty(int score) {
  if (platformCount <= minPlatformCount) {
    platformCount = minPlatformCount;
    return;
  }
  platformCount = startPlatformCount - (int)(score / 500);
}
