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
  // Update the views and hitbox
  updateViews();
  updateHitBox();

  // Check if the platform is under the screen
  if (isUnderScreen()) {
    setObsolete();
  }
}

bool Platform::isUnderScreen() const { return getY() > Utils::windowHeight; }

void Platform::updateHitBox() {
  setHitBox(getY(), getY() + getHeight(), getX(), getX() + getWidth());
}

void Platform::jumpedOn() { jumpCount++; }

int Platform::getJumpCount() const { return jumpCount; }

bool Platform::isObsoletePlatform() const { return isObsolete; }

void Platform::setObsolete() {
  isObsolete = true;
  if (hasBonusOnPlatform()) {
    // Set the bonus to obsolete to prevent player trying to use it without a
    // platform to jump on
    getBonus()->setObsolete();
  }
}

staticPlatform::staticPlatform(double width, double height, double x, double y)
    : Platform(width, height, x, y) {}

void staticPlatform::jumpedOn() {
    Platform::jumpedOn();
  if (getJumpCount() > 1) {
    // Notify the observers of the score change, because the player jumped on
    // the platform more than once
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

  // check if the platform is moving right or left
  int direction = movingRight ? 1 : -1;

  // Update the platform and the bonus if it exists
  setCoordinates(getX() + speed * direction * elapsedTime, getY());
  if (hasBonusOnPlatform()) {
    getBonus()->setCoordinates(getBonus()->getX() +
                                   speed * direction * elapsedTime,
                               getBonus()->getY());
  }

  // Check if the platform has reached the maximum distance it can move, or if
  // it has reached the window's edge. If so, change the direction of movement
  distanceReached += speed * elapsedTime;
  if (distanceReached > Utils::platformMoveDistance || getX() < 0 ||
      getX() + getWidth() > Utils::windowWidth) {
    movingRight = !movingRight;
    distanceReached = 0;
  }
}

void horizontalPlatform::jumpedOn() {
    Platform::jumpedOn();
  if (getJumpCount() > 1) {
    // Notify the observers of the score change, because the player jumped on
    // the platform more than once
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

  // check if the platform is moving up or down
  int direction = movingDown ? 1 : -1;

  // Update the platform and the bonus if it exists
  setCoordinates(getX(), getY() + speed * direction * elapsedTime);
  if (hasBonusOnPlatform()) {
    getBonus()->setCoordinates(getBonus()->getX(),
                               getBonus()->getY() +
                                   speed * direction * elapsedTime);
  }

  // Check if the platform has reached the maximum distance it can move, or if
  // it has reached the window's edge. If so, change the direction of movement
  distanceReached += speed * elapsedTime;
  if (distanceReached > Utils::platformMoveDistance || getY() < 0 ||
      getY() + getHeight() > Utils::windowHeight) {
    movingDown = !movingDown;
    distanceReached = 0;
  }
}

void verticalPlatform::jumpedOn() {
    Platform::jumpedOn();
  if (getJumpCount() > 1) {
    // Notify the observers of the score change, because the player jumped on
    // the platform more than once
    notify(-Utils::verticalPlatformScoreChange);
  }
}

temporaryPlatform::temporaryPlatform(double width, double height, double x,
                                     double y)
    : Platform(width, height, x, y) {}

void temporaryPlatform::jumpedOn() {
    Platform::jumpedOn();

  // Set the platform to obsolete so that it will be removed from the game
  setObsolete();
}
