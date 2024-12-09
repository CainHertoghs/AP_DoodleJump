//
// Created by cain on 24/11/24.
//

#include "Platform.h"
#include "Bonus.h"
#include "../utils.h"


Platform::Platform(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height,
                                                                                                         x, y,
                                                                                                         std::move(imagePath)) {

}

bool Platform::hasBonusOnPlatform() const {
    return hasBonus;
}

void Platform::setBonus(std::shared_ptr<Bonus> bonus) {
    this->bonus = bonus;
    hasBonus = true;
}

std::shared_ptr<Bonus> Platform::getBonus() const {
    return bonus;
}

void Platform::update(double elapsedTime) {
    setCoordinates(getX(), getY() + Utils::platformSpeed * static_cast<float>(elapsedTime));
}

staticPlatform::staticPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}

horizontalPlatform::horizontalPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {
    speed = Utils::platformSpeed;
}

verticalPlatform::verticalPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {
    speed = Utils::platformSpeed;
}

temporaryPlatform::temporaryPlatform(double width, double height, double x, double y, const std::string& imagePath) : Platform(
        width, height, x, y, imagePath) {

}
