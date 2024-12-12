//
// Created by cain on 8/12/24.
//

#include "PlayerView.h"
#include <iostream>

void PlayerView::update(std::pair<float,float > position) {
    x = position.first;
    y = position.second;
}

