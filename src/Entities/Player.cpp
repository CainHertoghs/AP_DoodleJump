//
// Created by cain on 24/11/24.
//

#include "Player.h"

#include <utility>

Player::Player(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height, x,
                                                                                                     y, std::move(imagePath)) {

}
