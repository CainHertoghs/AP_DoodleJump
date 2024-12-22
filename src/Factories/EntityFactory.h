//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYFACTORY_H
#define DOODLEJUMP_ENTITYFACTORY_H

/**
 * @file EntityFactory.h
 * @brief Header file for EntityFactory
 */

#include "../Enums/Enums.h"
#include <memory>

// Forward declarations
class Player;
class Platform;
class BGTile;
class Bonus;

/**
 * @class EntityFactory
 * @brief Abstract class for EntityFactory
 */
class EntityFactory {
public:
    /**
     * @brief Destructor for EntityFactory
     */
    virtual ~EntityFactory() = default;

    /**
     * @brief Create a player
     * @return The player
     */
  virtual std::shared_ptr<Player> createPlayer() = 0;

    /**
     * @brief Create a platform
     * @param x The x position of the platform
     * @param y The y position of the platform
     * @param platformType The type of the platform
     * @return The platform
     */
  virtual std::shared_ptr<Platform>
  createPlatform(float x, float y, PlatformType platformType) = 0;

    /**
     * @brief Create a background tile
     * @param x The x position of the background tile
     * @param y The y position of the background tile
     * @return The background tile
     */
  virtual std::shared_ptr<BGTile> createBGTile(float x, float y) = 0;

    /**
     * @brief Create a bonus
     * @param x The x position of the bonus
     * @param y The y position of the bonus
     * @param bonusType The type of the bonus
     * @return The bonus
     */
  virtual std::shared_ptr<Bonus> createBonus(float x, float y,
                                             BonusType bonusType) = 0;
};

#endif // DOODLEJUMP_ENTITYFACTORY_H
