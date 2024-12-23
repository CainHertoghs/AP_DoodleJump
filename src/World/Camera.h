//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_CAMERA_H
#define DOODLEJUMP_CAMERA_H

/**
 * @file Camera.h
 * @brief The header file for the camera class
 */

#include "../Entities/Subject.h"
#include "../utils.h"
#include <memory>

/**
 * @class Camera
 * @brief Class that represents the camera
 */
class Camera : public Subject {
private:
    /**
     * @brief The height of the camera
     */
  float height = Utils::windowHeight / 2.0;

public:
    /**
     * @brief The constructor of the camera
     */
  Camera() = default;

  /**
   * @brief The destructor of the camera
   */
  ~Camera() = default;

  /**
   * @brief Get how much higher the player is than the camera
   * @param playerY The y coordinate of the player
   * @return 0 if the player is below the camera, the difference between the player and the camera otherwise
   */
  [[nodiscard]] double getDeltaY(double playerY);
};

#endif // DOODLEJUMP_CAMERA_H
