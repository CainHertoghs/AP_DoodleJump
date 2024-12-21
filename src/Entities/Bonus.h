//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BONUS_H
#define DOODLEJUMP_BONUS_H

#include "../Enums/Enums.h"
#include "EntityModel.h"

class Bonus : public EntityModel {
private:
  bool underScreen = false;
  bool Obsolete = false;

public:
  Bonus(double width, double height, double x, double y);

  void update(double elapsedTime) override;

  void updateHitBox() override;

  virtual ~Bonus() = default;

  virtual void bonusUsed() = 0;

  [[nodiscard]] virtual BonusType getBonusType() const = 0;

  [[nodiscard]] bool isUnderScreen() const;

  void setObsolete();

  [[nodiscard]] bool isObsolete() const;
};

class Spring : public Bonus {
public:
  Spring(double width, double height, double x, double y);

  [[nodiscard]] BonusType getBonusType() const override;

  ~Spring() override = default;

    void bonusUsed() override;
};

class Jetpack : public Bonus {
public:
  Jetpack(double width, double height, double x, double y);

  [[nodiscard]] BonusType getBonusType() const override;

  ~Jetpack() override = default;

    void bonusUsed() override;
};

#endif // DOODLEJUMP_BONUS_H
