//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BONUS_H
#define DOODLEJUMP_BONUS_H

#include "EntityModel.h"
#include "../Enums/Enums.h"

class Bonus : public EntityModel {
private:
    bool underScreen = false;
public:
  Bonus(double width, double height, double x, double y);

  void update(double elapsedTime) override;

  void updateHitBox() override;

  virtual ~Bonus() = default;

  [[nodiscard]] virtual BonusType getBonusType() const = 0;

    [[nodiscard]] bool isUnderScreen() const;
};

class Spring : public Bonus {
public:
  Spring(double width, double height, double x, double y);

    [[nodiscard]] BonusType getBonusType() const override;

  ~Spring() override = default;
};

class Jetpack : public Bonus {
public:
  Jetpack(double width, double height, double x, double y);

    [[nodiscard]] BonusType getBonusType() const override;

  ~Jetpack() override = default;
};

#endif // DOODLEJUMP_BONUS_H
