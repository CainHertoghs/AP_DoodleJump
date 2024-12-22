//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_CONCRETEENTITYFACTORY_H
#define DOODLEJUMP_CONCRETEENTITYFACTORY_H

/**
 * @file ConcreteEntityFactory.h
 * @brief Header file for ConcreteEntityFactory
 */

#include "EntityFactory.h"

/**
 * @class ConcreteEntityFactory
 * @brief Concrete class for EntityFactory
 */
class ConcreteEntityFactory : public EntityFactory {
public:
    /**
     * @brief Create a player
     * @return The player
     */
  std::shared_ptr<Player> createPlayer() override;

    /**
     * @brief Create a platform
     * @param x The x position of the platform
     * @param y The y position of the platform
     * @param platformType The type of the platform
     * @return The platform
     */
  std::shared_ptr<Platform> createPlatform(float x, float y,
                                           PlatformType platformType) override;

  /**
   * @brief Create a background tile
   * @param x The x position of the background tile
   * @param y The y position of the background tile
   * @return The background tile
   */
  std::shared_ptr<BGTile> createBGTile(float x, float y) override;

    /**
     * @brief Create a bonus
     * @param x The x position of the bonus
     * @param y The y position of the bonus
     * @param bonusType The type of the bonus
     * @return The bonus
     */
  std::shared_ptr<Bonus> createBonus(float x, float y,
                                     BonusType bonusType) override;
};

#endif // DOODLEJUMP_CONCRETEENTITYFACTORY_H
