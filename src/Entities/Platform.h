//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLATFORM_H
#define DOODLEJUMP_PLATFORM_H

/**
 * @file Platform.h
 * @brief The header file for the Platform class
 */

#include "EntityModel.h"
#include <memory>

// Forward declaration of Bonus
class Bonus;

/**
 * @class Platform
 * @brief The abstract class that represents the platforms in the game. Inherits from EntityModel
 */
class Platform : public EntityModel {
private:
    /**
     * The bonus that might be on the platform
     */
  std::shared_ptr<Bonus> bonus = nullptr;

  /**
   * Whether the platform has a bonus
   */
  bool hasBonus = false;

  /**
   * The number of times the player has jumped on the platform
   */
  int jumpCount = 0;

    /**
     * Whether the platform is obsolete
     */
  bool isObsolete = false;

public:
    /**
     * @brief Construct a new Platform object
     * @param width The width of the platform
     * @param height The height of the platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     */
    Platform(double width, double height, double x, double y);

    /**
     * @brief Update the platform. Update views and hitbox (and bonus if it exists). Check if the platform is under the screen.
     * @param elapsedTime The time elapsed since the last update
     */
  void update(double elapsedTime) override;

    /**
     * @brief Update the hitbox of the platform
     */
  void updateHitBox() override;

    /**
     * @brief Check if the platform has a bonus
     * @return true if the platform has a bonus, false otherwise
     */
  [[nodiscard]] bool hasBonusOnPlatform() const;

    /**
     * @brief Set the bonus on the platform
     * @param bonus The bonus to set on the platform
     */
  void setBonus(std::shared_ptr<Bonus> bonus);

  /**
   * @brief Get the bonus on the platform
   * @return The bonus on the platform
   */
  [[nodiscard]] std::shared_ptr<Bonus> getBonus() const;

    /**
     * @brief The destructor for the Platform object
     */
  ~Platform() override = default;

  /**
   * @brief Check if the platform is under the screen
   * @return true if the platform is under the screen, false otherwise
   */
  [[nodiscard]] bool isUnderScreen() const;

    /**
     * @brief The action to be taken when the player jumps on the platform
     */
  virtual void JumpedOn();

  /**
   * @brief Get the number of times the player has jumped on the platform
   * @return The number of times the player has jumped on the platform
   */
  [[nodiscard]] int getJumpCount() const;

    /**
     * @brief Check if the platform is obsolete
     * @return true if the platform is obsolete, false otherwise
     */
  [[nodiscard]] bool isObsoletePlatform() const;

    /**
     * @brief Set the platform as obsolete
     */
  void setObsolete();
};

/**
 * @class staticPlatform
 * @brief The class that represents the static platforms in the game. Inherits from Platform
 */
class staticPlatform : public Platform {
public:
    /**
     * @brief Construct a new staticPlatform object
     * @param width The width of the platform
     * @param height The height of the platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     */
  staticPlatform(double width, double height, double x, double y);

    /**
     * @brief The destructor for the staticPlatform object
     */
  ~staticPlatform() override = default;

    /**
     * @brief The action to be taken when the player jumps on the platform
     */
  void JumpedOn() override;
};

/**
 * @class horizontalPlatform
 * @brief The class that represents the horizontal moving platforms in the game. Inherits from Platform
 */
class horizontalPlatform : public Platform {
private:
    /**
     * The speed of the platform
     */
  double speed = 0;

    /**
     * Whether the platform is moving right
     */
  bool movingRight = true;

    /**
     * The distance the platform has moved
     */
  double distanceReached = 0;

public:
    /**
     * @brief Construct a new horizontalPlatform object
     * @param width The width of the platform
     * @param height The height of the platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     */
  horizontalPlatform(double width, double height, double x, double y);

    /**
     * @brief The destructor for the horizontalPlatform object
     */
  ~horizontalPlatform() override = default;

    /**
     * @brief Update the platform. Update the position of the platform
     * @param elapsedTime The time elapsed since the last update
     */
  void update(double elapsedTime) override;

    /**
     * @brief The action to be taken when the player jumps on the platform
     */
  void JumpedOn() override;
};

/**
 * @class verticalPlatform
 * @brief The class that represents the vertical moving platforms in the game. Inherits from Platform
 */
class verticalPlatform : public Platform {
private:
    /**
     * The speed of the platform
     */
  double speed = 0;

    /**
     * Whether the platform is moving down
     */
  bool movingDown = true;

    /**
     * The distance the platform has moved
     */
  double distanceReached = 0;

public:
    /**
     * @brief Construct a new verticalPlatform object
     * @param width The width of the platform
     * @param height The height of the platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     */
  verticalPlatform(double width, double height, double x, double y);

    /**
     * @brief The destructor for the verticalPlatform object
     */
  ~verticalPlatform() override = default;

    /**
     * @brief Update the platform. Update the position of the platform
     * @param elapsedTime The time elapsed since the last update
     */
  void update(double elapsedTime) override;

    /**
     * @brief The action to be taken when the player jumps on the platform
     */
  void JumpedOn() override;
};

/**
 * @class temporaryPlatform
 * @brief The class that represents the temporary platforms in the game. Inherits from Platform
 */
class temporaryPlatform : public Platform {
public:
    /**
     * @brief Construct a new temporaryPlatform object
     * @param width The width of the platform
     * @param height The height of the platform
     * @param x The x coordinate of the platform
     * @param y The y coordinate of the platform
     */
  temporaryPlatform(double width, double height, double x, double y);

    /**
     * @brief The destructor for the temporaryPlatform object
     */
  ~temporaryPlatform() override = default;

    /**
     * @brief The action to be taken when the player jumps on the platform
     */
  void JumpedOn() override;
};

#endif // DOODLEJUMP_PLATFORM_H
