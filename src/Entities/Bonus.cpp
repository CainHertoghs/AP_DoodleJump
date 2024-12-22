//
// Created by cain on 24/11/24.
//

#include "Bonus.h"
#include "../utils.h"

Bonus::Bonus(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {}

void Bonus::update(double elapsedTime) {
    // update the views and hitbox
  updateViews();
  updateHitBox();

  // check if the bonus is under the screen
  if (getY() > Utils::windowHeight) {
    underScreen = true;
  }
}

void Bonus::updateHitBox() {
  setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}

bool Bonus::isUnderScreen() const { return underScreen; }

void Bonus::setObsolete() { Obsolete = true; }

bool Bonus::isObsolete() const { return Obsolete; }

Spring::Spring(double width, double height, double x, double y)
    : Bonus(width, height, x, y) {}

BonusType Spring::getBonusType() const { return BonusType::SPRING; }

void Spring::bonusUsed() { notify(Utils::springScoreChange); }

Jetpack::Jetpack(double width, double height, double x, double y)
    : Bonus(width, height, x, y) {}

BonusType Jetpack::getBonusType() const { return BonusType::JETPACK; }

void Jetpack::bonusUsed() { notify(Utils::jetpackScoreChange); }
