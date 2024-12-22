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
    // Update the player's position
  setCoordinates(getX() + velocityX * elapsedTime,
                 getY() + velocityY * elapsedTime);

  // Update the player's velocity
  if (isJumping) {
    if (boost > 0) {
      // Jump height is proportional to the square root of the jump speed
      velocityY = jumpSpeed * std::sqrt(boost);
      boost = 0;
      isJumping = false;
    } else {
      velocityY = jumpSpeed;
      isJumping = false;
    }
  } else {
      // Gravity is applied to the player
    float decelerationTime = elapsedTime;

    // If the player is using a jetpack, apply the jetpack's boost
    if (usingJetpack) {
      velocityY = jumpSpeed * std::sqrt(boost);
      if (jetpackTime > 3) {
          // Jetpack runs out of fuel after 3 seconds, loose the jetpack
        usingJetpack = false;
        jetpackTime = 0;
        boost = 0;
      } else if (jetpackTime + elapsedTime > 3) {
          // If the jetpack runs out of fuel during this frame, calculate the remaining time with the jetpack
        decelerationTime = jetpackTime + elapsedTime - 3;
        jetpackTime = 0;
        usingJetpack = false;
        boost = 0;
      } else {
          // If the jetpack is still active, increase the jetpack time
        decelerationTime = 0;
        jetpackTime += elapsedTime;
      }
    }
    // Apply gravity when player is not using jetpack
    velocityY += accelerationY * decelerationTime;
  }

  // update the player's horizontal velocity, when arrows released
  if (!horizontalMovement) {
    if (velocityX > 0) {
        // Decelerate the player when moving right
      velocityX -= accelerationX * elapsedTime;
      if (velocityX < 0) {
          // Stop horizontal movement
        velocityX = 0;
      }
    } else if (velocityX < 0) {
        // Decelerate the player when moving left
      velocityX += accelerationX * elapsedTime;
      if (velocityX > 0) {
          // Stop horizontal movement
        velocityX = 0;
      }
    }
  }

  // Player on the left side of the screen, move to the right side
  if (getHitBox().right < 0) {
    setCoordinates(Utils::windowWidth - 0.5 * getWidth(), getY());
  }
  // Player on the right side of the screen, move to the left side
  if (getHitBox().left > Utils::windowWidth) {
    setCoordinates(0 - 0.5 * getWidth(), getY());
  }
  // Player under the screen, set underScreen to true
  if (getHitBox().top > Utils::windowHeight) {
    underScreen = true;
  }

  // Update the player's hitbox and views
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
    // Adjust hitbox for player's nose and empty space in texture
  float NoseRight = !facingLeft ? 0.25 * getWidth() : 0.20 * getWidth();
  float NoseLeft = facingLeft ? 0.25 * getWidth() : 0.20 * getWidth();
  setHitBox(getY(), getY() + getHeight(), getX() + NoseLeft,
            getX() + getWidth() - NoseRight);
}

void Player::useBoost(BonusType type) {
    // Apply the boost to the player based on the bonus type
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

bool Player::usingBoost() const { return boost > 0; }

void Player::setNotJumping() { isJumping = false; }
