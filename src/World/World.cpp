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
  platforms.push_back(factory->createPlatform(
      Utils::platformStartX, Utils::platformStartY, PlatformType::STATIC));
  platforms.front()->attach(score);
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

  bgTiles.push_back(factory->createBGTile(0, 0));
  bgTiles.push_back(factory->createBGTile(0, -Utils::windowHeight));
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
      if (platform->hasBonusOnPlatform()) {
        if (player->getHitBox().isColliding(
                platform->getBonus()->getHitBox()) &&
            !player->usingBoost()) {
          switch (platform->getBonus()->getBonusType()) {
          case BonusType::SPRING:
            player->useBoost(BonusType::SPRING);
            player->jump();
            player->setCoordinates(player->getX(), platform->getHitBox().top -
                                                       player->getHeight());
            platform->JumpedOn();
            break;
          case BonusType::JETPACK:
            player->setNotJumping();
            player->useBoost(BonusType::JETPACK);
            break;
          }
          platform->getBonus()->bonusUsed();
          platform->getBonus()->setObsolete();
        }
      } else {
        player->jump();
        player->setCoordinates(player->getX(),
                               platform->getHitBox().top - player->getHeight());
        platform->JumpedOn();
      }
    }
    platform->update(elapsedTime);
  }

  for (size_t i = 0; i < platforms.size();) {
    if (platforms[i]->isObsoletePlatform()) {
      platforms[i]->removeViews();
      platforms[i]->detach(score);
      platforms.erase(platforms.begin() + i);
    } else {
      i++;
    }
  }

  for (auto &bgTile : bgTiles) {
    if (bgTile->isUnderScreen()) {
      bgTile->setCoordinates(bgTile->getX(), bgTile->getY() -
                                                 Utils::windowHeight -
                                                 Utils::bgTileHeight);
    }
  }

  for (size_t i = 0; i < bonuses.size();) {
    if (bonuses[i]->isUnderScreen() || bonuses[i]->isObsolete()) {
      bonuses[i]->removeViews();
        bonuses[i]->detach(score);
      bonuses.erase(bonuses.begin() + i);
    } else {
      i++;
    }
  }

  for (const auto &bgTile : bgTiles) {
    bgTile->update(elapsedTime);
  }

  for (const auto &bonus : bonuses) {
    bonus->update(elapsedTime);
  }

  player->update(elapsedTime);
  if (player->isUnderScreen()) {
    reset();
  } else {
    float deltaY = camera->getDeltaY(player->getY());
    if (deltaY > 0) {
      if (platforms.size() < platformCount &&
          height > -Utils::playerJumpHeight) {
        makePlatforms(platformCount - (int)platforms.size());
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
  setDifficulty(score->getScore());
}

void World::movePlayerLeft() { player->moveLeft(); }

void World::movePlayerRight() { player->moveRight(); }

void World::stopHorizontalMovement() { player->stopHorizontalMovement(); }

void World::makePlatforms(int amount) {
  float averageDistance = (Utils::playerJumpHeight + height) / amount;
  if (averageDistance < Utils::platformheight) {
    return;
  }
  float margin = averageDistance * 0.1;
  if (averageDistance + margin > Utils::playerJumpHeight) {
    averageDistance = Utils::playerJumpHeight;
    margin = 0;
  }
  for (int i = 0; i < amount; i++) {
    float nextPlatformYDelta = Random::getInstance().randNumber(
        averageDistance - margin, averageDistance + margin);
    float nextPlatformX = Random::getInstance().randNumber(
        0.0f, Utils::windowWidth - Utils::platformwidth);
    auto type = Random::getInstance().selectWithChance<PlatformType>(
        platformTypeChances);
    platforms.push_back(factory->createPlatform(
        nextPlatformX, height - nextPlatformYDelta, type));
    platforms.back()->attach(score);
    height -= nextPlatformYDelta;

    // Add bonus if chance is met
    if (Random::getInstance().randNumber(0, 100) < bonusChance) {
      auto bonusType = Random::getInstance().selectWithChance<BonusType>(
          {{BonusType::SPRING, 50}, {BonusType::JETPACK, 50}});
      float bonusX;
      float bonusY;
      switch (bonusType) {
      case BonusType::SPRING:
        bonusX = Random::getInstance().randNumber(
            platforms[platforms.size() - 1]->getX(),
            platforms[platforms.size() - 1]->getX() + Utils::platformwidth -
                Utils::springWidth);
        bonusY = platforms[platforms.size() - 1]->getY() - Utils::springHeight;
        break;
      case BonusType::JETPACK:
        bonusX = Random::getInstance().randNumber(
            platforms[platforms.size() - 1]->getX(),
            platforms[platforms.size() - 1]->getX() + Utils::platformwidth -
                Utils::jetpackWidth);
        bonusY = platforms[platforms.size() - 1]->getY() - Utils::jetpackHeight;
        break;
      }
      bonuses.push_back(factory->createBonus(bonusX, bonusY, bonusType));
      bonuses.back()->attach(score);
      platforms[platforms.size() - 1]->setBonus(bonuses[bonuses.size() - 1]);
      height -= bonuses[bonuses.size() - 1]->getHeight();
    }
  }
}

void World::attachScore(const std::shared_ptr<Score> &score) {
  this->score = score;
  camera->attach(score);
}

void World::reset() {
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
  height = 0;
  player->reset();
  camera->reset();
  score->reset();
  platformTypeChances = {{PlatformType::STATIC, 100},
                         {PlatformType::HORIZONTAL, 0},
                         {PlatformType::VERTICAL, 0},
                         {PlatformType::TEMPORARY, 0}};
  bonusChance = 0;
  createWorld();
}

void World::setDifficulty(int score) {
  if (platformCount <= minPlatformCount) {
    platformCount = minPlatformCount;
    return;
  }
  platformCount = startPlatformCount - (int)(score / 500);

  if (platformTypeChances[PlatformType::STATIC] !=
      Utils::minStaticPlatformChance) {
    platformTypeChances[PlatformType::STATIC] =
        originalChances[PlatformType::STATIC] - (int)(score / 200);
    if (platformTypeChances[PlatformType::STATIC] <
        Utils::minStaticPlatformChance) {
      platformTypeChances[PlatformType::STATIC] =
          Utils::minStaticPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::HORIZONTAL] !=
      Utils::maxHorizontalPlatformChance) {
    platformTypeChances[PlatformType::HORIZONTAL] =
        originalChances[PlatformType::HORIZONTAL] + (int)(score / 200);
    if (platformTypeChances[PlatformType::HORIZONTAL] >
        Utils::maxHorizontalPlatformChance) {
      platformTypeChances[PlatformType::HORIZONTAL] =
          Utils::maxHorizontalPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::VERTICAL] !=
      Utils::maxVerticalPlatformChance) {
    platformTypeChances[PlatformType::VERTICAL] =
        originalChances[PlatformType::VERTICAL] + (int)(score / 500);
    if (platformTypeChances[PlatformType::VERTICAL] >
        Utils::maxVerticalPlatformChance) {
      platformTypeChances[PlatformType::VERTICAL] =
          Utils::maxVerticalPlatformChance;
    }
  }
  if (platformTypeChances[PlatformType::TEMPORARY] !=
      Utils::maxTemporaryPlatformChance) {
    platformTypeChances[PlatformType::TEMPORARY] =
        originalChances[PlatformType::TEMPORARY] + (int)(score / 750);
    if (platformTypeChances[PlatformType::TEMPORARY] >
        Utils::maxTemporaryPlatformChance) {
      platformTypeChances[PlatformType::TEMPORARY] =
          Utils::maxTemporaryPlatformChance;
    }
  }

  if (bonusChance < Utils::maxBonusChance) {
    bonusChance = (int)(score / 100);
  }
}
