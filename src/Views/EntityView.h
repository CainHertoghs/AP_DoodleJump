//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYVIEW_H
#define DOODLEJUMP_ENTITYVIEW_H

/**
 * @file EntityView.h
 * @brief The header file for the EntityView class
 */

#include "../Score/Observer.h"
#include <chrono>
#include <utility>

/**
 * @class EntityView
 * @brief The class that represents the view of an entity
 */
class EntityView {
private:
    /**
     * @brief Boolean that indicates if the entity has no purpose
     */
  bool noPurpose = false;

protected:
    /**
     * @brief The x coordinate of the entity
     */
  double x = 0;

    /**
     * @brief The y coordinate of the entity
     */
  double y = 0;

public:
  /**
   * @brief Update the entity view
   * @param Elapsed time since last update
   */
  virtual void update(std::pair<float, float> position) = 0;

  /**
   * @brief The destructor for the EntityView class
   */
  virtual ~EntityView() = default;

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
   * Set the entity view to obsolete
   */
  void remove();

    /**
     * Check if the entity view has no purpose
     * @return True if the entity view has no purpose, false otherwise
     */
  [[nodiscard]] bool hasNoPurpose() const;
};

#endif // DOODLEJUMP_ENTITYVIEW_H
