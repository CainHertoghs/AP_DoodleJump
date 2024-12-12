//
// Created by cain on 24/11/24.
//

#include "BGTile.h"


BGTile::BGTile(double width, double height, double x, double y) : EntityModel(width, height, x,
                                                                                                     y) {

}

void BGTile::update(double elapsedTime) {
    setCoordinates(getX(), getY() + 1);
}
