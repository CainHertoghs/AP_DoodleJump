//
// Created by cain on 24/11/24.
//

#include "Platform.h"

#include <utility>

Platform::Platform(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height,
                                                                                                         x, y,
                                                                                                         std::move(imagePath)) {

}

bool Platform::hasBonusOnPlatform() const {
    return hasBonus;
}

void Platform::setBonus(Bonus *bonus) {
    this->bonus = bonus;
    hasBonus = true;
}

Bonus *Platform::getBonus() const {
    return bonus;
}

staticPlatform::staticPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}

horizontalPlatform::horizontalPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}

verticalPlatform::verticalPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}

temporaryPlatform::temporaryPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}
