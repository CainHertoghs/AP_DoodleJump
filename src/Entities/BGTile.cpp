//
// Created by cain on 24/11/24.
//

#include "BGTile.h"


BGTile::BGTile(double width, double height, double x, double y, std::string imagePath) : EntityModel(width, height, x,
                                                                                                     y, std::move(imagePath)) {

}

void BGTile::update(double elapsedTime) {
    setCoordinates(getX(), getY() + 1);
}
