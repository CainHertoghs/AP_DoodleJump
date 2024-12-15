//
// Created by cain on 8/12/24.
//

#include "BonusView.h"

void BonusView::update(std::pair<float, float> position) {
    x = position.first;
    y = position.second;
}

BonusView::BonusView(BonusType type) {
    this->type = type;
}

BonusType BonusView::getType() const {
    return type;
}
