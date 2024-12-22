//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLAYER_H
#define DOODLEJUMP_PLAYER_H

/**
 * @file Player.h
 * @brief The header file for the Player class
 */

#include "../Enums/Enums.h"
#include "EntityModel.h"

/**
 * @class Player
 * @brief The class that represents the player in the game
 */
class Player : public EntityModel {
private:
    /**
     * The speed at which the player will jump
     */
  double jumpSpeed = 0;

    /**
     * The speed at which the player will move horizontally
     */
  double horizontalSpeed = 0;

    /**
     * The acceleration of the player in the y direction ("gravity")
     */
  double accelerationY = 0;

    /**
     * The acceleration of the player in the x direction ("air resistance")
     */
  double accelerationX = 0;

  /**
   * The current velocity of the player in the y direction
   */
  double velocityY = 0;

    /**
     * The current velocity of the player in the x direction
     */
  double velocityX = 0;

  /**
   * Boost is the amount that the player will jump higher
   */
  double boost = 0;

  /**
   * The time that the player has been using the jetpack
   */
  double jetpackTime = 0;

    /**
     * If the player is using the jetpack
     */
  bool usingJetpack = false;

  /**
   * If the player is jumping
   */
  bool isJumping = false;

    /**
     * If the player is moving horizontally
     */
  bool horizontalMovement = false;

    /**
     * If the player is falling
     */
  bool underScreen = false;

    /**
     * If the player is facing left (for animation). Ignore if not using animation
     */
  bool facingLeft = true;
public:
    /**
     * @brief The constructor for the Player class
     * @param width The width of the player
     * @param height The height of the player
     * @param x The x position of the player
     * @param y The y position of the player
     */
  Player(double width, double height, double x, double y);

    /**
     * @brief The destructor for the Player class
     */
  ~Player() override = default;

    /**
     * @brief Update the player position
     * @param elapsedTime The time that has passed
     */
  void update(double elapsedTime) override;

    /**
     * @brief Update the hitbox of the player
     */
  void updateHitBox() override;

  /**
   * @brief Make the player jump
   */
  void jump();

    /**
     * @brief Check if the player is falling
     */
  [[nodiscard]] bool isFalling() const;

    /**
     * @brief Move the player left
     */
  void moveLeft();

    /**
     * @brief Move the player right
     */
  void moveRight();

    /**
     * @brief Decelerate the player's horizontal movement until it stops
     */
  void stopHorizontalMovement();

    /**
     * @brief Reset the player object
     */
  void reset();

    /**
     * @brief Check if the player is under the screen
     */
  [[nodiscard]] bool isUnderScreen() const;

    /**
     * @brief Set the player's boost
     * @param boost The amount of boost
     */
  void useBoost(BonusType type);

  /**
   * @brief Check if the player is using boost
   * @return True if the player is using boost, false otherwise
   */
  [[nodiscard]] bool usingBoost() const;

  /**
   * @brief Set the isJumping variable to false
   */
  void setNotJumping();
};

#endif // DOODLEJUMP_PLAYER_H
