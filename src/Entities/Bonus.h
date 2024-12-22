//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BONUS_H
#define DOODLEJUMP_BONUS_H

/**
 * @file Bonus.h
 * @brief The header file for the Bonus class
 */

#include "../Enums/Enums.h"
#include "EntityModel.h"

/**
 * @class Bonus
 * @brief The abstract class that represents a bonus in the game. Inherits from EntityModel
 */
class Bonus : public EntityModel {
private:
    /**
     * @brief Whether the bonus is under the screen
     */
  bool underScreen = false;

    /**
     * @brief Whether the bonus is obsolete, i.e. it has been used
     */
  bool Obsolete = false;

public:
    /**
     * @brief Construct a new Bonus object
     * @param width The width of the bonus
     * @param height The height of the bonus
     * @param x The x coordinate of the bonus
     * @param y The y coordinate of the bonus
     */
  Bonus(double width, double height, double x, double y);

    /**
     * @brief Update the bonus. Check if it is under the screen and update the views and hitbox
     * @param elapsedTime The time elapsed since the last update
     */
  void update(double elapsedTime) override;

    /**
     * @brief Update the hitbox of the bonus
     */
  void updateHitBox() override;

  /**
   * @brief Destroy the Bonus object
   */
  ~Bonus() override = default;

    /**
     * @brief Notify the observers that the bonus has been used. (Pure virtual)
     */
  virtual void bonusUsed() = 0;

  /**
   * @brief Get the type of the bonus (Pure virtual)
   * @return The type of the bonus
   */
  [[nodiscard]] virtual BonusType getBonusType() const = 0;

    /**
     * @brief Check if the bonus is under the screen
     * @return True if the bonus is under the screen, false otherwise
     */
  [[nodiscard]] bool isUnderScreen() const;

    /**
     * @brief Set the bonus as obsolete
     */
  void setObsolete();

    /**
     * @brief Check if the bonus is obsolete
     * @return True if the bonus is obsolete, false otherwise
     */
  [[nodiscard]] bool isObsolete() const;
};

/**
 * @class Spring
 * @brief The class that represents the Spring bonus. Inherits from Bonus
 */
class Spring : public Bonus {
public:
    /**
     * @brief Construct a new Spring object
     * @param width The width of the spring
     * @param height The height of the spring
     * @param x The x coordinate of the spring
     * @param y The y coordinate of the spring
     */
  Spring(double width, double height, double x, double y);

    /**
     * @brief Get the type of the bonus
     * @return The type of the bonus
     */
  [[nodiscard]] BonusType getBonusType() const override;

    /**
     * @brief Destroy the Spring object
     */
  ~Spring() override = default;

    /**
     * @brief Notify the observers that the spring has been used
     */
  void bonusUsed() override;
};

/**
 * @class Jetpack
 * @brief The class that represents the Jetpack bonus. Inherits from Bonus
 */
class Jetpack : public Bonus {
public:
    /**
     * @brief Construct a new Jetpack object
     * @param width The width of the jetpack
     * @param height The height of the jetpack
     * @param x The x coordinate of the jetpack
     * @param y The y coordinate of the jetpack
     */
  Jetpack(double width, double height, double x, double y);

    /**
     * @brief Get the type of the bonus
     * @return The type of the bonus
     */
  [[nodiscard]] BonusType getBonusType() const override;

    /**
     * @brief Destroy the Jetpack object
     */
  ~Jetpack() override = default;

    /**
     * @brief Notify the observers that the jetpack has been used
     */
  void bonusUsed() override;
};

#endif // DOODLEJUMP_BONUS_H
