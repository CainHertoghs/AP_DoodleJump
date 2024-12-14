//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLAYER_H
#define DOODLEJUMP_PLAYER_H

#include "EntityModel.h"

class Player : public EntityModel {
private:
  float jumpSpeed = 0;
  float horizontalSpeed = 0;
  float accelerationY = 0;
  float accelerationX = 0;
  float velocityY = 0;
  float velocityX = 0;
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

  bool isFalling() const;

  void moveLeft();

  void moveRight();

  void stopHorizontalMovement();

  void reset();

  bool isUnderScreen() const;
};

#endif // DOODLEJUMP_PLAYER_H
