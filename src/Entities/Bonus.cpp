//
// Created by cain on 24/11/24.
//

#include "Bonus.h"

Bonus::Bonus(double width, double height, double x, double y)
    : EntityModel(width, height, x, y) {}

void Bonus::update(double elapsedTime) { setCoordinates(getX(), getY() + 1); }

Spring::Spring(double width, double height, double x, double y)
    : Bonus(width, height, x, y) {}

Jetpack::Jetpack(double width, double height, double x, double y)
    : Bonus(width, height, x, y) {}
