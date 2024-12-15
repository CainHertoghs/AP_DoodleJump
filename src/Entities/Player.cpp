//
// Created by cain on 24/11/24.
//

#include "Player.h"
#include "../utils.h"
#include <cmath>

Player::Player(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {
  jumpSpeed = -Utils::playerJumpSpeed;
  horizontalSpeed = Utils::playerHorizontalSpeed;
  accelerationY = Utils::playerAcceleration;
  accelerationX = Utils::playerAcceleration * 2;
}

void Player::update(double elapsedTime) {
  setCoordinates(getX() + velocityX * elapsedTime,
                 getY() + velocityY * elapsedTime);
  if (isJumping) {
    if (boost > 0) {
      // Jump height is proportional to the square of the jump speed
      velocityY = jumpSpeed * std::sqrt(boost);
      boost = 0;
      isJumping = false;
    } else {
      velocityY = jumpSpeed;
      isJumping = false;
    }
  } else {
    float decelerationTime = elapsedTime;
    if (usingJetpack) {
        velocityY = jumpSpeed * std::sqrt(boost);
      if (jetpackTime > 3) {
        usingJetpack = false;
        jetpackTime = 0;
        boost = 0;
      } else if (jetpackTime + elapsedTime > 3) {
        decelerationTime = jetpackTime + elapsedTime - 3;
        jetpackTime = 0;
        usingJetpack = false;
        boost = 0;
      } else {
        decelerationTime = 0;
        jetpackTime += elapsedTime;
      }
    }
    velocityY += accelerationY * decelerationTime;
  }

  if (!horizontalMovement) {
    if (velocityX > 0) {
      velocityX -= accelerationX * static_cast<float>(elapsedTime);
      if (velocityX < 0) {
        velocityX = 0;
      }
    } else if (velocityX < 0) {
      velocityX += accelerationX * static_cast<float>(elapsedTime);
      if (velocityX > 0) {
        velocityX = 0;
      }
    }
  }
  if (getHitBox().right < 0) {
    setCoordinates(Utils::windowWidth - 0.5 * getWidth(), getY());
  }
  if (getHitBox().left > Utils::windowWidth) {
    setCoordinates(0 - 0.5 * getWidth(), getY());
  }
  if (getHitBox().top > Utils::windowHeight) {
    underScreen = true;
  }
  updateViews();
  updateHitBox();
}

void Player::jump() { isJumping = true; }

bool Player::isFalling() const { return velocityY >= 0; }

void Player::moveLeft() {
  horizontalMovement = true;
  velocityX = -horizontalSpeed;
}

void Player::moveRight() {
  horizontalMovement = true;
  velocityX = horizontalSpeed;
}

void Player::stopHorizontalMovement() { horizontalMovement = false; }

void Player::reset() {
  setCoordinates(Utils::playerStartX, Utils::playerStartY);
  velocityY = 0;
  velocityX = 0;
  horizontalMovement = false;
  isJumping = false;
  underScreen = false;
  updateHitBox();
  updateViews();
}

bool Player::isUnderScreen() const { return underScreen; }

void Player::updateHitBox() {
  float NoseRight = !facingLeft ? 0.25 * getWidth() : 0.20 * getWidth();
  float NoseLeft = facingLeft ? 0.25 * getWidth() : 0.20 * getWidth();
  setHitBox(getY(), getY() + getHeight(), getX() + NoseLeft,
            getX() + getWidth() - NoseRight);
}

void Player::useBoost(BonusType type) {
  switch (type) {
  case BonusType::JETPACK:
    boost = Utils::jetpackBoost;
    usingJetpack = true;
    break;
  case BonusType::SPRING:
    boost = Utils::springBoost;
    break;
  }
}

bool Player::usingBoost() {
    return boost > 0;
}

void Player::setNotJumping() {
    isJumping = false;
}
