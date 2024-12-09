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

    void update(double elapsedTime) override;

    bool hasBonus = false;

public:
    Platform(double width, double height, double x, double y, std::string imagePath);

    [[nodiscard]] bool hasBonusOnPlatform() const;

    void setBonus(std::shared_ptr<Bonus> bonus);

    [[nodiscard]] std::shared_ptr<Bonus> getBonus() const;

    virtual ~Platform() = default;
};

class staticPlatform : public Platform {
public:
    staticPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~staticPlatform() override = default;
};

class horizontalPlatform : public Platform {
private:
    double speed = 0;
public:
    horizontalPlatform(double width, double height, double x, double y, const std::string& imagePath);

    ~horizontalPlatform() override = default;
};

class verticalPlatform : public Platform {
private:
    double speed = 0;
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
