//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_BONUS_H
#define DOODLEJUMP_BONUS_H

#include "EntityModel.h"

class Bonus : public EntityModel {
public:
    Bonus(double width, double height, double x, double y, std::string imagePath);

    void update(double elapsedTime) override;

    virtual ~Bonus() = default;
};

class Spring : public Bonus {
public:
    Spring(double width, double height, double x, double y, std::string imagePath);

    ~Spring() override = default;

};

class Jetpack : public Bonus {
public:
    Jetpack(double width, double height, double x, double y, std::string imagePath);

    ~Jetpack() override = default;

};

#endif //DOODLEJUMP_BONUS_H
