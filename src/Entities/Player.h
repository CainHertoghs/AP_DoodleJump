//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLAYER_H
#define DOODLEJUMP_PLAYER_H

#include "../Enums/Enums.h"
#include "EntityModel.h"

class Player : public EntityModel {
private:
  float jumpSpeed = 0;
  float horizontalSpeed = 0;
  float accelerationY = 0;
  float accelerationX = 0;
  float velocityY = 0;
  float velocityX = 0;
  /**
   * Boost is the amount that the player will jump higher
   */
  float boost = 0;
  float jetpackTime = 0;
  bool usingJetpack = false;
  bool isJumping = false;
  bool horizontalMovement = false;
  bool underScreen = false;
  bool facingLeft = true;

public:
  Player(double width, double height, double x, double y);

  virtual ~Player() = default;

  void update(double elapsedTime) override;

  void updateHitBox() override;

  void jump();

  [[nodiscard]] bool isFalling() const;

  void moveLeft();

  void moveRight();

  void stopHorizontalMovement();

  void reset();

  [[nodiscard]] bool isUnderScreen() const;

  void useBoost(BonusType type);

  [[nodiscard]] bool usingBoost();

  void setNotJumping();
};

#endif // DOODLEJUMP_PLAYER_H
