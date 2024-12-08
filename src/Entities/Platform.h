//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_PLATFORM_H
#define DOODLEJUMP_PLATFORM_H

#include "EntityModel.h"
#include "../utils.h"
#include <memory>

class Bonus;

class Platform : public EntityModel {
private:
    std::shared_ptr<Bonus> bonus = nullptr;

    bool hasBonus = false;

public:
    Platform(double width, double height, double x, double y, std::string imagePath);

    [[nodiscard]] bool hasBonusOnPlatform() const;

    void setBonus(Bonus *bonus);

    [[nodiscard]] Bonus *getBonus() const;

    virtual ~Platform() = default;
};

class staticPlatform : public Platform {
public:
    staticPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~staticPlatform() override = default;
};

class horizontalPlatform : public Platform {
private:
    double speed = Utils::platformSpeed;
public:
    horizontalPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~horizontalPlatform() override = default;
};

class verticalPlatform : public Platform {
private:
    double speed = Utils::platformSpeed;
public:
    verticalPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~verticalPlatform() override = default;
};

class temporaryPlatform : public Platform {
public:
    temporaryPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~temporaryPlatform() override = default;
};


#endif //DOODLEJUMP_PLATFORM_H
