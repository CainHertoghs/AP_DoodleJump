//
// Created by cain on 23/11/24.
//

#ifndef DOODLEJUMP_UTILS_H
#define DOODLEJUMP_UTILS_H

#include <string>

namespace Utils {
    const int windowHeight = 800;
    const int windowWidth = 600;
    const float score_y = 10;
    const float score_x = 10;
    const float highScore_x = 10;
    const float highScore_y = 40;
    const int font_size = 20;
    const int fps = 60;

    const float platformSpeed = 0.5;
    const float platformwidth = 50;
    const float platformheight = 17;
    const float platformStartY = windowHeight - platformheight;
    const float platformStartX = windowWidth / 2.0 - platformwidth / 2.0;
    const std::string greenPlatformImage = "green-tile.png";
    const std::string bluePlatformImage = "blue-tile.png";
    const std::string yellowPlatformImage = "yellow-tile.png";
    const std::string redPlatformImage = "red-tile.png";

    const float playerAcceleration = 200;
    const float playerJumpSpeed = 350;
    const float playerWidth = 60;
    const float playerHeight = 60;
    const float playerStartX = windowWidth / 2.0 - playerWidth / 2.0;
    const float playerStartY = 500;
    const std::string playerImageLeft = "blue-lik-left.png";
    const std::string playerImageRight = "blue-lik-right.png";
    const std::string playerJumpLeft = "blue-lik-left-odskok.png";
    const std::string playerJumpRight = "blue-lik-right-odskok.png";
}

#endif // DOODLEJUMP_UTILS_H



