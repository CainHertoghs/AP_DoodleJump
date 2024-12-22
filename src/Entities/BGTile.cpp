//
// Created by cain on 24/11/24.
//

#include "BGTile.h"
#include "../utils.h"

BGTile::BGTile(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {}

void BGTile::update(double elapsedTime) {
    // set underScreen to false, because world can move the tile up
  underScreen = false;

  // update the views and hitbox
  updateViews();
  updateHitBox();

  // check if the tile is under the screen
  if (getHitBox().top > Utils::windowHeight) {
    underScreen = true;
  }
}

bool BGTile::isUnderScreen() const { return underScreen; }

void BGTile::updateHitBox() {
  setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}
