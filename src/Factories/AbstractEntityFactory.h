//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ABSTRACTENTITYFACTORY_H
#define DOODLEJUMP_ABSTRACTENTITYFACTORY_H

/**
 * @file AbstractEntityFactory.h
 * @brief Header file for AbstractEntityFactory
 */

#include "../Enums/Enums.h"
#include <memory>

// Forward declarations
class Player;
class Platform;
class BGTile;
class Bonus;

/**
 * @class AbstractEntityFactory
 * @brief Abstract class for AbstractEntityFactory
 */
class AbstractEntityFactory {
public:
  /**
   * @brief Destructor for AbstractEntityFactory
   */
  virtual ~AbstractEntityFactory() = default;

  /**
   * @brief Create a player
   * @return The player
   */
  virtual std::unique_ptr<Player> createPlayer() = 0;

  /**
   * @brief Create a platform
   * @param x The x position of the platform
   * @param y The y position of the platform
   * @param platformType The type of the platform
   * @return The platform
   */
  virtual std::unique_ptr<Platform>
  createPlatform(double x, double y, PlatformType platformType) = 0;

  /**
   * @brief Create a background tile
   * @param x The x position of the background tile
   * @param y The y position of the background tile
   * @return The background tile
   */
  virtual std::unique_ptr<BGTile> createBGTile(double x, double y) = 0;

  /**
   * @brief Create a bonus
   * @param x The x position of the bonus
   * @param y The y position of the bonus
   * @param bonusType The type of the bonus
   * @return The bonus
   */
  virtual std::shared_ptr<Bonus> createBonus(double x, double y,
                                             BonusType bonusType) = 0;
};

#endif // DOODLEJUMP_ABSTRACTENTITYFACTORY_H
