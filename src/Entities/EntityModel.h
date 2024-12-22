//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_ENTITYMODEL_H
#define DOODLEJUMP_ENTITYMODEL_H

/**
 * @file EntityModel.h
 * @brief The header file for the EntityModel class
 */

#include "../Views/EntityView.h"
#include "Subject.h"
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

/**
 * @class EntityHitBox
 * @brief Represents an invisible box around an entity that is used for collision and out of bounds detection
 */
struct EntityHitBox {
    /**
     * @brief The constructor for the EntityHitBox
     */
  EntityHitBox(double top, double bottom, double left, double right)
      : top(top), bottom(bottom), left(left), right(right) {}

      /**
       * @brief The top of the hitbox
       */
  double top;

    /**
     * @brief The bottom of the hitbox
     */
  double bottom;

    /**
     * @brief The left of the hitbox
     */
  double left;

    /**
     * @brief The right of the hitbox
     */
  double right;

    /**
     * @brief Check if the hitbox is colliding with another hitbox
     * @param other The other hitbox
     * @return True if the hitboxes are colliding, false otherwise
     */
  [[nodiscard]] bool isColliding(const EntityHitBox &other) const {
      // They are not colliding if:
      // 1. The top of the current hitbox is below the bottom of the other hitbox (under the other hitbox)
      // 2. The bottom of the current hitbox is above the top of the other hitbox (above the other hitbox)
      // 3. The left of the current hitbox is to the right of the right of the other hitbox (to the right of the other hitbox)
      // 4. The right of the current hitbox is to the left of the left of the other hitbox (to the left of the other hitbox)
    return top < other.bottom && bottom > other.top && left < other.right &&
           right > other.left;
  }
};

/**
 * @class EntityModel
 * @brief Represents the abstract model of an entity in the game. Inherited from the Subject class
 */
class EntityModel : public Subject {
private:
    /**
     * @brief The views of the entity
     */
  std::vector<std::shared_ptr<EntityView>> views;

    /**
     * @brief The width of the entity
     */
  double width;

    /**
     * @brief The height of the entity
     */
  double height;

    /**
     * @brief The x coordinate of the entity
     */
  double x;

    /**
     * @brief The y coordinate of the entity
     */
  double y;

    /**
     * @brief The hitbox of the entity
     */
  EntityHitBox hitBox{y, y + height, x, x + width};

public:

    /**
     * @brief The constructor for the EntityModel
     * @param width The width of the entity
     * @param height The height of the entity
     * @param x The x coordinate of the entity
     * @param y The y coordinate of the entity
     */
  EntityModel(double width, double height, double x, double y);

    /**
     * @brief Get the width of the entity
     * @return The width of the entity
     */
  [[nodiscard]] double getWidth() const;

  /**
   * @brief Get the height of the entity
   * @return The height of the entity
   */
  [[nodiscard]] double getHeight() const;

    /**
     * @brief Set the coordinates of the entity
     * @param x The x coordinate
     * @param y The y coordinate
     */
  void setCoordinates(double x, double y);

  /**
   * @brief Get the x coordinate of the entity
   * @return The x coordinate of the entity
   */
  [[nodiscard]] double getX() const;

    /**
     * @brief Get the y coordinate of the entity
     * @return The y coordinate of the entity
     */
  [[nodiscard]] double getY() const;

    /**
     * @brief Add a view to the entity
     * @param view The view to add
     */
  void addView(const std::shared_ptr<EntityView> &view);

    /**
     * @brief Remove all views from the entity
     */
  void removeViews();

    /**
     * @brief Update the views of the entity
     */
  void updateViews();

    /**
     * @brief Update the entity (Pure virtual)
     * @param elapsedTime The time elapsed since the last update
     */
  virtual void update(double elapsedTime) = 0;

    /**
     * @brief Update the hitbox of the entity (Pure virtual)
     */
  virtual void updateHitBox() = 0;

    /**
     * @brief Set the hitbox of the entity
     * @param top The top of the hitbox
     * @param bottom The bottom of the hitbox
     * @param left The left of the hitbox
     * @param right The right of the hitbox
     */
  void setHitBox(double top, double bottom, double left, double right);

    /**
     * @brief Get the hitbox of the entity
     * @return The hitbox of the entity
     */
  [[nodiscard]] const EntityHitBox &getHitBox() const;

    /**
     * @brief The destructor for the EntityModel
     */
  virtual ~EntityModel() = default;
};

#endif // DOODLEJUMP_ENTITYMODEL_H
