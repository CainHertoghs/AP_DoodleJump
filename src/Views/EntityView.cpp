//
// Created by cain on 8/12/24.
//

#include "EntityView.h"

double EntityView::getX() const { return x; }

double EntityView::getY() const { return y; }

void EntityView::remove() { noPurpose = true; }

bool EntityView::hasNoPurpose() const { return noPurpose; }

void EntityView::update(std::pair<float, float> position) {
  x = position.first;
  y = position.second;
}
