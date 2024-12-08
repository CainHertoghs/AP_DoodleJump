//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BGTILE_H
#define DOODLEJUMP_BGTILE_H

#include "EntityModel.h"

class BGTile : public EntityModel {
public:
    BGTile(double width, double height, double x, double y, std::string imagePath);

    virtual ~BGTile() = default;
};


#endif //DOODLEJUMP_BGTILE_H
