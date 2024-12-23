//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_PLAYERVIEW_H
#define DOODLEJUMP_PLAYERVIEW_H

/**
 * @file PlayerView.h
 * @brief The header file for the PlayerView class
 */

#include "EntityView.h"

/**
 * @class PlayerView
 * @brief The class that represents the view of the player. Inherits from EntityView
 */
class PlayerView : public EntityView {
public:
    /**
     * @brief Construct a new PlayerView object
     */
  void update(std::pair<float, float> position) override;

    /**
     * @brief Destroy the PlayerView object
     */
  ~PlayerView() override = default;
};

#endif // DOODLEJUMP_PLAYERVIEW_H
