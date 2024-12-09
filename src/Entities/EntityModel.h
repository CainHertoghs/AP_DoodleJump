//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_ENTITYMODEL_H
#define DOODLEJUMP_ENTITYMODEL_H

#include "Subject.h"
#include "../Views/EntityView.h"
#include <utility>
#include <vector>
#include <memory>
#include <string>

class EntityModel : public Subject {
private:
    std::vector<std::shared_ptr<EntityView>> views;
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

    void addView(const std::shared_ptr<EntityView>& view);

    void removeView(const std::shared_ptr<EntityView>& view);

    void updateViews();

    virtual void update(double elapsedTime) = 0;

    virtual ~EntityModel() = default;
};


#endif //DOODLEJUMP_ENTITYMODEL_H
