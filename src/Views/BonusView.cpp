//
// Created by cain on 8/12/24.
//

#include "BonusView.h"

BonusView::BonusView(BonusType type) { this->type = type; }

BonusType BonusView::getType() const { return type; }
