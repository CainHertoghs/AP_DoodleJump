//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BGTILE_H
#define DOODLEJUMP_BGTILE_H

#include "EntityModel.h"

class BGTile : public EntityModel {
private:
  bool underScreen = false;

public:
  BGTile(double width, double height, double x, double y);

  void update(double elapsedTime) override;

  virtual ~BGTile() = default;

  bool isUnderScreen() const;

  void updateHitBox() override;
};

#endif // DOODLEJUMP_BGTILE_H
