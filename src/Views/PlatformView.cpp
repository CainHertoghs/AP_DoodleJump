//
// Created by cain on 8/12/24.
//

#include "PlatformView.h"

PlatformView::PlatformView(PlatformType type) : EntityView(){
    this->type = type;
}

void PlatformView::update(std::pair<float, float> position) {
    x = position.first;
    y = position.second;
}

PlatformType PlatformView::getType() const {
    return type;
}
