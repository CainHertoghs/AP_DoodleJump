//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_PLATFORMVIEW_H
#define DOODLEJUMP_PLATFORMVIEW_H

/**
 * @file PlatformView.h
 * @brief The header file for the PlatformView class
 */

#include "../Enums/Enums.h"
#include "EntityView.h"

/**
 * @class PlatformView
 * @brief Class that represents the view of a platform. Inherits from EntityView
 */
class PlatformView : public EntityView {
private:
    /**
     * @brief The type of the platform
     */
  PlatformType type;

public:
    /**
     * @brief Constructor for the PlatformView
     * @param type The type of the platform
     */
  explicit PlatformView(PlatformType type);

    /**
     * @brief Update the platform view
     * @param position The position of the platform
     */
  void update(std::pair<float, float> position) override;

    /**
     * @brief Destructor for the PlatformView
     */
  ~PlatformView() override = default;

  /**
   * @brief Get the type of the platform
   * @return The type of the platform
   */
  [[nodiscard]] PlatformType getType() const;
};

#endif // DOODLEJUMP_PLATFORMVIEW_H
