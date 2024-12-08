//
// Created by cain on 24/11/24.
//

#include "EntityModel.h"

void EntityModel::setWidth(double width) {
    this->width = width;
}

void EntityModel::setHeight(double height) {
    this->height = height;
}

void EntityModel::setCoordinates(double x, double y) {
    this->x = x;
    this->y = y;
}

double EntityModel::getX() const {
    return x;
}

double EntityModel::getY() const {
    return y;
}

EntityModel::EntityModel(double width, double height, double x, double y, std::string imagePath) : width(width),
                                                                                                   height(height), x(x),
                                                                                                   y(y), imagePath(
                std::move(imagePath)) {}

double EntityModel::getWidth() const {
    return width;
}

double EntityModel::getHeight() const {
    return height;
}
