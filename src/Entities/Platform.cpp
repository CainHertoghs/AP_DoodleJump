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
  if (isUnderScreen()) {
    isObsolete = true;
    if (hasBonusOnPlatform()) {
      getBonus()->setObsolete();
    }
  }
}

bool Platform::isUnderScreen() const { return getY() > Utils::windowHeight; }

void Platform::updateHitBox() {
  setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}

void Platform::JumpedOn() {
    jumpCount++;
}

int Platform::getJumpCount() const { return jumpCount; }

bool Platform::isObsoletePlatform() const { return isObsolete; }

void Platform::setObsolete() {
  isObsolete = true;
  if (hasBonusOnPlatform()) {
    getBonus()->setObsolete();
  }
}

staticPlatform::staticPlatform(double width, double height, double x, double y)
    : Platform(width, height, x, y) {}

void staticPlatform::JumpedOn() {
    Platform::JumpedOn();
    if (getJumpCount() > 1) {
        notify(-Utils::staticPlatformScoreChange);
    }
}

horizontalPlatform::horizontalPlatform(double width, double height, double x,
                                       double y)
    : Platform(width, height, x, y) {
  speed = Utils::platformSpeed;
}

void horizontalPlatform::update(double elapsedTime) {
  Platform::update(elapsedTime);
  int direction = movingRight ? 1 : -1;
  setCoordinates(getX() + speed * direction * elapsedTime, getY());
  if (hasBonusOnPlatform()) {
    getBonus()->setCoordinates(getBonus()->getX() +
                                   speed * direction * elapsedTime,
                               getBonus()->getY());
  }
  distanceReached += speed * elapsedTime;
  if (distanceReached > Utils::platformMoveDistance || getX() < 0 ||
      getX() + getWidth() > Utils::windowWidth) {
    movingRight = !movingRight;
    distanceReached = 0;
  }
}

void horizontalPlatform::JumpedOn() {
    Platform::JumpedOn();
    if (getJumpCount() > 1) {
        notify(-Utils::horizontalPlatformScoreChange);
    }
}

verticalPlatform::verticalPlatform(double width, double height, double x,
                                   double y)
    : Platform(width, height, x, y) {
  speed = Utils::platformSpeed;
}

void verticalPlatform::update(double elapsedTime) {
  Platform::update(elapsedTime);
  int direction = movingDown ? 1 : -1;
  setCoordinates(getX(), getY() + speed * direction * elapsedTime);
  if (hasBonusOnPlatform()) {
    getBonus()->setCoordinates(getBonus()->getX(),
                               getBonus()->getY() +
                                   speed * direction * elapsedTime);
  }
  distanceReached += speed * elapsedTime;
  if (distanceReached > Utils::platformMoveDistance || getY() < 0 ||
      getY() + getHeight() > Utils::windowHeight) {
    movingDown = !movingDown;
    distanceReached = 0;
  }
}

void verticalPlatform::JumpedOn() {
    Platform::JumpedOn();
    if (getJumpCount() > 1) {
        notify(-Utils::verticalPlatformScoreChange);
    }
}

temporaryPlatform::temporaryPlatform(double width, double height, double x,
                                     double y)
    : Platform(width, height, x, y) {}

void temporaryPlatform::JumpedOn() {
  Platform::JumpedOn();
  setObsolete();
}
