//
// Created by cain on 24/11/24.
//

#include "BGTile.h"
#include "../utils.h"

BGTile::BGTile(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {}

void BGTile::update(double elapsedTime) {
  underScreen = false;
  updateViews();
  updateHitBox();
  if (getHitBox().top > Utils::windowHeight) {
    underScreen = true;
  }
}

bool BGTile::isUnderScreen() const { return underScreen; }

void BGTile::updateHitBox() {
    setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}
