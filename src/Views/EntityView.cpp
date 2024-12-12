//
// Created by cain on 8/12/24.
//

#include "EntityView.h"

float EntityView::getX() const { return x; }

float EntityView::getY() const { return y; }

void EntityView::remove() {
    noPurpose = true;
}

bool EntityView::hasNoPurpose() const {
    return noPurpose;
}
