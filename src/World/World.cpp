//
// Created by cain on 24/11/24.
//

#include "World.h"
#include "../Entities/BGTile.h"
#include "../Entities/Bonus.h"
#include "../Entities/Platform.h"
#include "../Entities/Player.h"
#include "../Factories/ConcreteEntityFactory.h"
#include "../utils.h"
#include "../Toolbox/Random.h"
#include "Camera.h"
#include "../Score/Score.h"
#include <thread>

World &World::getInstance() {
  static World instance;
  return instance;
}

void World::createWorld() {
  platforms.push_back(factory->createPlatform(Utils::platformStartX, Utils::platformStartY, STATIC));
    makePlatforms(-100, Utils::platformStartY);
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
      player->setCoordinates(player->getX(), platform->getHitBox().top - player->getHeight());
    }
    platform->update(elapsedTime);
  }
  player->update(elapsedTime);

  float deltaY = camera->getDeltaY(player->getY());
  if (deltaY > 0) {
      platformDelta += deltaY;
      if (platformDelta > 90) {
          std::thread(&World::makePlatforms, this, height - platformDelta, height).detach();
            platformDelta = 0;
      }
      score->update((int)deltaY);
    for (auto &platform : platforms) {
      platform->setCoordinates(platform->getX(), platform->getY() + deltaY);
    }
    player->setCoordinates(player->getX(), player->getY() + deltaY);
  }

}

void World::movePlayerLeft() { player->moveLeft(); }

void World::movePlayerRight() { player->moveRight(); }

void World::stopHorizontalMovement() { player->stopHorizontalMovement(); }

void World::makePlatforms(float end, float start) {
    if (start != 0) {
        height = start;
    }

    bool repeat = true;
    while (repeat) {
        bool platformCreated = false;
        for (float i = 1; i < std::min(Utils::playerJumpHeight, std::abs(height - end)); i += 5) {
            if (Random::getInstance().randNumber(0, 100) < Utils::platformChance) {
                float x = Random::getInstance().randNumber(
                        0.0f, static_cast<float>(Utils::windowWidth) - Utils::platformwidth
                );

                platforms.push_back(factory->createPlatform(x, height - i, STATIC));
                height -= i + Utils::platformheight;
                platformCreated = true;
                break;
            }
        }
        repeat = (!platformCreated && (height - end > Utils::playerJumpHeight)) || (platformCreated && height > end) ;
    }
}

void World::attachScore(const std::shared_ptr<Score> &score) {
    this->score = score;
}

