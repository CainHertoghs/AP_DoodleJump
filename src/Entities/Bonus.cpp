//
// Created by cain on 24/11/24.
//

#include "Bonus.h"


Bonus::Bonus(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height, x, y,
                                                                                                   std::move(
                                                                                                           imagePath)) {}

void Bonus::update(double elapsedTime) {
    setCoordinates(getX(), getY() + 1);
}

Spring::Spring(double width, double height, double x, double y, std::string imagePath) : Bonus(width, height, x, y,
                                                                                               std::move(imagePath)) {}

Jetpack::Jetpack(double width, double height, double x, double y, std::string imagePath) : Bonus(width, height, x, y,
                                                                                                 std::move(
                                                                                                         imagePath)) {}
