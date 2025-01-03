//
// Created by cain on 8/12/24.
//

#include "PlatformView.h"

PlatformView::PlatformView(PlatformType type) : EntityView() {
  this->type = type;
}

PlatformType PlatformView::getType() const { return type; }
