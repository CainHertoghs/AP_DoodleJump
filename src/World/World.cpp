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

World &World::getInstance() {
  static World instance;
  return instance;
}

void World::createWorld() {
  ConcreteEntityFactory factory;
  std::shared_ptr<Platform> platform = factory.createPlatform(STATIC);
  platform->setCoordinates(Utils::platformStartX, Utils::platformStartY);
  platform->updateViews();
  platforms.push_back(platform);
}

World::World() {
  ConcreteEntityFactory factory;
  player = factory.createPlayer();
}

void World::update(double elapsedTime) {
    for (const auto &platform : platforms) {
        if (player->getHitBox().isColliding(platform->getHitBox()) && player->isFalling() && player->getHitBox().bottom < platform->getHitBox().bottom) {
            player->jump();
        }
        platform->update(elapsedTime);
    }
    player->update(elapsedTime);


}

void World::movePlayerLeft() {
    player->moveLeft();
}

void World::movePlayerRight() {
    player->moveRight();
}

void World::stopHorizontalMovement() {
    player->stopHorizontalMovement();
}
