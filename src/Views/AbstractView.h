//
// Created by cain on 3/01/25.
//

#ifndef DOODLEJUMP_ABSTRACTVIEW_H
#define DOODLEJUMP_ABSTRACTVIEW_H

#include <utility>

class AbstractView {
public:
  /**
   * @brief Update the entity view
   * @param position The position of the entity
   */
  virtual void update(std::pair<float, float> position) = 0;

    /**
     * @brief Set the entity view to obsolete
     */
  virtual void remove() = 0;
};

#endif //DOODLEJUMP_ABSTRACTVIEW_H
