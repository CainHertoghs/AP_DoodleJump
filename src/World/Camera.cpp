//
// Created by cain on 24/11/24.
//

#include "Camera.h"
#include "../Views/PlayerView.h"

float Camera::getDeltaY(float playerY) {
  float delta = height - playerY;
  if (delta > 0) {
      notify(delta);
    return delta;
  }
  return 0;
}

void Camera::reset() { height = Utils::windowHeight / 2.0; }
