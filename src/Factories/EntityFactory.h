//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYFACTORY_H
#define DOODLEJUMP_ENTITYFACTORY_H

#include "../Enums/Enums.h"
#include <memory>

class Player;
class Platform;
class BGTile;
class Bonus;

class EntityFactory {
public:
  virtual std::shared_ptr<Player> createPlayer() = 0;

  virtual std::shared_ptr<Platform>
  createPlatform(float x, float y, PlatformType platformType) = 0;

  virtual std::shared_ptr<BGTile> createBGTile(float x, float y) = 0;

  virtual std::shared_ptr<Bonus> createBonus(float x, float y,
                                             BonusType bonusType) = 0;
};

#endif // DOODLEJUMP_ENTITYFACTORY_H
