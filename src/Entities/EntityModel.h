//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_ENTITYMODEL_H
#define DOODLEJUMP_ENTITYMODEL_H

#include "Subject.h"
#include <utility>
#include <string>

class EntityModel {
private:
    double width;
    double height;
    double x;
    double y;
    std::string imagePath;
public:
    EntityModel(double width, double height, double x, double y, std::string imagePath);

    [[nodiscard]] double getWidth() const;

    [[nodiscard]] double getHeight() const;

    void setWidth(double width);

    void setHeight(double height);

    void setCoordinates(double x, double y);

    [[nodiscard]] double getX() const;

    [[nodiscard]] double getY() const;
};


#endif //DOODLEJUMP_ENTITYMODEL_H
