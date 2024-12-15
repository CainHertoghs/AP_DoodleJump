//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_CONCRETEENTITYFACTORY_H
#define DOODLEJUMP_CONCRETEENTITYFACTORY_H

#include "EntityFactory.h"

class ConcreteEntityFactory : public EntityFactory {
public:
  std::shared_ptr<Player> createPlayer() override;

  std::shared_ptr<Platform> createPlatform(float x, float y,
                                           PlatformType platformType) override;

  std::shared_ptr<BGTile> createBGTile(float x, float y) override;

  std::shared_ptr<Bonus> createBonus(float x, float y,
                                     BonusType bonusType) override;
};

#endif // DOODLEJUMP_CONCRETEENTITYFACTORY_H
