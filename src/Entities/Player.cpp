//
// Created by cain on 24/11/24.
//

#include "Player.h"
#include "../utils.h"

Player::Player(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {
  jumpSpeed = -Utils::playerJumpSpeed;
  accelerationY = Utils::playerAcceleration;
  accelerationX = Utils::playerAcceleration;
}

void Player::update(double elapsedTime) {
  setCoordinates(getX() + velocityX * elapsedTime,
                 getY() + velocityY * elapsedTime);
  if (isJumping) {
    velocityY = jumpSpeed;
    isJumping = false;
  } else
    velocityY += accelerationY * static_cast<float>(elapsedTime);
  updateViews();
  updateHitBox();
}

void Player::jump() {
    isJumping = true;
}

bool Player::isFalling() const {
    return velocityY >= 0;
}
