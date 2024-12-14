//
// Created by cain on 24/11/24.
//

#include "EntityModel.h"

void EntityModel::setWidth(double width) { this->width = width; }

void EntityModel::setHeight(double height) { this->height = height; }

void EntityModel::setCoordinates(double x, double y) {
  this->x = x;
  this->y = y;
}

double EntityModel::getX() const { return x; }

double EntityModel::getY() const { return y; }

EntityModel::EntityModel(double width, double height, double x, double y)
    : width(width), height(height), x(x), y(y) {}

double EntityModel::getWidth() const { return width; }

double EntityModel::getHeight() const { return height; }

void EntityModel::addView(const std::shared_ptr<EntityView> &view) {
  views.push_back(view);
}

void EntityModel::removeViews() {
  for (const auto &view : views) {
    view->remove();
  }
  views.clear();
}

void EntityModel::updateViews() {
  for (const auto &view : views) {
    view->update({x, y});
  }
}

const EntityHitBox &EntityModel::getHitBox() const { return hitBox; }

std::shared_ptr<EntityView> EntityModel::getView() const {
  if (views.empty()) {
    return nullptr;
  }
  return views[0];
}

void EntityModel::setHitBox(double top, double bottom, double left,
                            double right) {
  hitBox.top = top;
  hitBox.bottom = bottom;
  hitBox.left = left;
  hitBox.right = right;
}
