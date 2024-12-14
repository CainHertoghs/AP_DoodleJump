//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_ENTITYMODEL_H
#define DOODLEJUMP_ENTITYMODEL_H

#include "../Views/EntityView.h"
#include "Subject.h"
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct EntityHitBox {
  EntityHitBox(double top, double bottom, double left, double right)
      : top(top), bottom(bottom), left(left), right(right) {}
  double top;
  double bottom;
  double left;
  double right;
  [[nodiscard]] bool isColliding(const EntityHitBox &other) const {
    return top < other.bottom && bottom > other.top && left < other.right &&
           right > other.left;
  }
};

class EntityModel : public Subject {
private:
  std::vector<std::shared_ptr<EntityView>> views;
  double width;
  double height;
  double x;
  double y;
  std::string imagePath;
  EntityHitBox hitBox{y, y + height, x, x + width};

public:
  EntityModel(double width, double height, double x, double y);

  [[nodiscard]] double getWidth() const;

  [[nodiscard]] double getHeight() const;

  void setWidth(double width);

  void setHeight(double height);

  void setCoordinates(double x, double y);

  [[nodiscard]] double getX() const;

  [[nodiscard]] double getY() const;

  void addView(const std::shared_ptr<EntityView> &view);

  void removeViews();

  [[nodiscard]] virtual std::shared_ptr<EntityView> getView() const;

  void updateViews();

  virtual void update(double elapsedTime) = 0;

    virtual void updateHitBox() = 0;

    void setHitBox(double top, double bottom, double left, double right);

  [[nodiscard]] const EntityHitBox &getHitBox() const;

  virtual ~EntityModel() = default;
};

#endif // DOODLEJUMP_ENTITYMODEL_H
