//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_BGTILEVIEW_H
#define DOODLEJUMP_BGTILEVIEW_H

/**
 * @file BGTileView.h
 * @brief The header file for the BGTileView class
 */

#include "EntityView.h"

/**
 * @class BGTileView
 * @brief Class that represents the view of the background tiles. Inherits from EntityView
 */
class BGTileView : public EntityView {
public:
    /**
     * @brief Update the view of the background tile
     */
  void update(std::pair<float, float> position) override;
};

#endif // DOODLEJUMP_BGTILEVIEW_H
