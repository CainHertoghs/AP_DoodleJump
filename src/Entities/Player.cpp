//
// Created by cain on 24/11/24.
//

#include "Player.h"
#include "../utils.h"

Player::Player(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height, x,
                                                                                                     y, std::move(imagePath)) {
    jumpSpeed = -Utils::playerJumpSpeed;
    accelerationY = Utils::playerAcceleration;
    accelerationX = Utils::playerAcceleration;
}

void Player::update(double elapsedTime) {
    setCoordinates(getX() + velocityX * elapsedTime, getY() + velocityY *elapsedTime);
    if (getY() > Utils::windowHeight-Utils::playerHeight * 1.5) {
        velocityY = jumpSpeed;
    } else
        velocityY += accelerationY * static_cast<float>(elapsedTime);
    updateViews();
}
