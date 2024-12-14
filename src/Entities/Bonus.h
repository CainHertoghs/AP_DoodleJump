//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BONUS_H
#define DOODLEJUMP_BONUS_H

#include "EntityModel.h"

class Bonus : public EntityModel {
public:
  Bonus(double width, double height, double x, double y);

  void update(double elapsedTime) override;

  void updateHitBox() override;

  virtual ~Bonus() = default;
};

class Spring : public Bonus {
public:
  Spring(double width, double height, double x, double y);

  ~Spring() override = default;
};

class Jetpack : public Bonus {
public:
  Jetpack(double width, double height, double x, double y);

  ~Jetpack() override = default;
};

#endif // DOODLEJUMP_BONUS_H
