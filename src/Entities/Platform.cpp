//
// Created by cain on 24/11/24.
//

#include "Platform.h"
#include "../utils.h"
#include "Bonus.h"

Platform::Platform(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {}

bool Platform::hasBonusOnPlatform() const { return hasBonus; }

void Platform::setBonus(std::shared_ptr<Bonus> bonus) {
  this->bonus = bonus;
  hasBonus = true;
}

std::shared_ptr<Bonus> Platform::getBonus() const { return bonus; }

void Platform::update(double elapsedTime) {
  updateViews();
  updateHitBox();
}

bool Platform::isUnderScreen() const { return getY() > Utils::windowHeight; }

void Platform::updateHitBox() {
    setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}

staticPlatform::staticPlatform(double width, double height, double x, double y)
    : Platform(width, height, x, y) {}

horizontalPlatform::horizontalPlatform(double width, double height, double x,
                                       double y)
    : Platform(width, height, x, y) {
  speed = Utils::platformSpeed;
}

verticalPlatform::verticalPlatform(double width, double height, double x,
                                   double y)
    : Platform(width, height, x, y) {
  speed = Utils::platformSpeed;
}

temporaryPlatform::temporaryPlatform(double width, double height, double x,
                                     double y)
    : Platform(width, height, x, y) {}
