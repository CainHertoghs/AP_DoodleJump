//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_CAMERA_H
#define DOODLEJUMP_CAMERA_H

#include "../utils.h"
#include <memory>

class Camera {
private:
  float height = Utils::windowHeight / 2.0;

public:
  Camera() = default;
  ~Camera() = default;

  [[nodiscard]] float getDeltaY(float playerY) const;

  void reset();
};

#endif // DOODLEJUMP_CAMERA_H
