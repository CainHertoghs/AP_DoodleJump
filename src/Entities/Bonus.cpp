//
// Created by cain on 24/11/24.
//

#include "Bonus.h"

#include <utility>

Bonus::Bonus(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height, x, y,
                                                                                                   std::move(
                                                                                                           imagePath)) {}

Spring::Spring(double width, double height, double x, double y, std::string imagePath) : Bonus(width, height, x, y,
                                                                                               std::move(imagePath)) {}

Jetpack::Jetpack(double width, double height, double x, double y, std::string imagePath) : Bonus(width, height, x, y,
                                                                                                 std::move(
                                                                                                         imagePath)) {}
