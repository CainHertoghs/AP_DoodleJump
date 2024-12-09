//
// Created by cain on 24/11/24.
//

#include "World.h"
#include "../utils.h"
#include "../Entities/Player.h"
#include "../Factories/ConcreteEntityFactory.h"

World &World::getInstance() {
    static World instance;
    return instance;
}

void World::createWorld() {

}

World::World() {
    ConcreteEntityFactory factory;
    player = factory.createPlayer();
}

void World::update(double elapsedTime) {
    player->update(elapsedTime);
}
