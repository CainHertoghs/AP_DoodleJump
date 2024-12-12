//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYVIEW_H
#define DOODLEJUMP_ENTITYVIEW_H

#include "../Score/Observer.h"
#include <chrono>
#include <utility>

class EntityView {
private:
    bool noPurpose = false;
protected:
  float x;

  float y;

public:
  /**
   * @brief Update the entity view
   * @param Elapsed time since last update
   */
  virtual void update(std::pair<float, float> position) = 0;
  virtual ~EntityView() = default;

  float getX() const;

  float getY() const;

    void remove();

    bool hasNoPurpose() const;
};

#endif // DOODLEJUMP_ENTITYVIEW_H
