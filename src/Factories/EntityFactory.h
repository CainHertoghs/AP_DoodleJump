//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYFACTORY_H
#define DOODLEJUMP_ENTITYFACTORY_H

#include <memory>
#include "../Enums/Enums.h"

class Player;
class Platform;
class BGTile;
class Bonus;

class EntityFactory {
public:
    virtual std::shared_ptr<Player> createPlayer() = 0;

    virtual std::shared_ptr<Platform> createPlatform(PlatformType platformType) = 0;

    virtual std::shared_ptr<BGTile> createBGTile() = 0;

    virtual std::shared_ptr<Bonus> createBonus(BonusType bonusType) = 0;
};


#endif //DOODLEJUMP_ENTITYFACTORY_H
