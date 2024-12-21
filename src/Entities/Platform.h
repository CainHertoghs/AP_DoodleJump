//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLATFORM_H
#define DOODLEJUMP_PLATFORM_H

#include "EntityModel.h"
#include <memory>

class Bonus;

class Platform : public EntityModel {
private:
  std::shared_ptr<Bonus> bonus = nullptr;

  bool hasBonus = false;

  int jumpCount = 0;

  bool isObsolete = false;

public:
  void update(double elapsedTime) override;

  void updateHitBox() override;

  Platform(double width, double height, double x, double y);

  [[nodiscard]] bool hasBonusOnPlatform() const;

  void setBonus(std::shared_ptr<Bonus> bonus);

  [[nodiscard]] std::shared_ptr<Bonus> getBonus() const;

  virtual ~Platform() = default;

  [[nodiscard]] bool isUnderScreen() const;

  virtual void JumpedOn();

  [[nodiscard]] int getJumpCount() const;

  [[nodiscard]] bool isObsoletePlatform() const;

  void setObsolete();
};

class staticPlatform : public Platform {
public:
  staticPlatform(double width, double height, double x, double y);

  ~staticPlatform() override = default;

    void JumpedOn() override;
};

class horizontalPlatform : public Platform {
private:
  double speed = 0;
  bool movingRight = true;
  double distanceReached = 0;

public:
  horizontalPlatform(double width, double height, double x, double y);

  ~horizontalPlatform() override = default;

  void update(double elapsedTime) override;

  void JumpedOn() override;
};

class verticalPlatform : public Platform {
private:
  double speed = 0;
  bool movingDown = true;
  double distanceReached = 0;

public:
  verticalPlatform(double width, double height, double x, double y);

  ~verticalPlatform() override = default;

  void update(double elapsedTime) override;

    void JumpedOn() override;
};

class temporaryPlatform : public Platform {
public:
  temporaryPlatform(double width, double height, double x, double y);

  ~temporaryPlatform() override = default;

  void JumpedOn() override;
};

#endif // DOODLEJUMP_PLATFORM_H
