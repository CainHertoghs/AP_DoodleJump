//
// Created by cain on 24/11/24.
//

#include "Camera.h"

double Camera::getDeltaY(double playerY) {
  double delta = height - playerY;
  if (delta > 0) {
      // Notify the score observer
    notify(delta);
    return delta;
  }
  return 0;
}
