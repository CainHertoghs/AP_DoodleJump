//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLAYER_H
#define DOODLEJUMP_PLAYER_H


#include "EntityModel.h"
#include "../utils.h"

class Player : public EntityModel {
private:
    float jumpSpeed = Utils::playerJumpSpeed;
    float acceleration = Utils::playerAcceleration;
    float velocity = 0;
public:
    Player(double width, double height, double x, double y, std::string imagePath);

    virtual ~Player() = default;
};


#endif //DOODLEJUMP_PLAYER_H
