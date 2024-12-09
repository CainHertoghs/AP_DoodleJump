//
// Created by cain on 8/12/24.
//

#include "PlayerView.h"
#include <iostream>

void PlayerView::update(std::pair<double,double > position) {
    x = position.first;
    y = position.second;
}

void PlayerView::print() {
    std::cout << "Player position: " << x << " " << y << std::endl;
}

double PlayerView::getX() const {
    return x;
}

double PlayerView::getY() const {
    return y;
}
