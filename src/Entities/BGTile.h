//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BGTILE_H
#define DOODLEJUMP_BGTILE_H

/**
 * @file BGTile.h
 * @brief This is the header file for the BGTile class
 */

#include "EntityModel.h"

/**
 * @class BGTile
 * @brief Class that represents the background tiles, inherits from EntityModel
 */
class BGTile : public EntityModel {
private:
    /**
     * @brief Boolean that indicates if the tile is under the screen
     */
  bool underScreen = false;

public:
    /**
     * @brief Constructor for the BGTile
     * @param width The width of the tile
     * @param height The height of the tile
     * @param x The x coordinate of the tile
     * @param y The y coordinate of the tile
     */
  BGTile(double width, double height, double x, double y);

    /**
     * @brief Update the tile. Checks if the tile is under the screen and updates hitbox and views.
     * @param elapsedTime The time elapsed
     */
  void update(double elapsedTime) override;

    /**
     * @brief Destructor for the BGTile
     */
  ~BGTile() override = default;

  /**
   * @brief Check if the tile is under the screen
   * @return True if the tile is under the screen, false otherwise
   */
  bool isUnderScreen() const;

    /**
     * @brief Update the hitbox of the tile
     */
  void updateHitBox() override;
};

#endif // DOODLEJUMP_BGTILE_H
