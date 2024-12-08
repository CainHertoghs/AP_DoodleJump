//
// Created by cain on 23/11/24.
//

#ifndef DOODLEJUMP_UTILS_H
#define DOODLEJUMP_UTILS_H

#endif //DOODLEJUMP_UTILS_H

namespace Utils {
    int windowHeight = 1000;
    int windowWidth = 600;
    float score_y = 10;
    float score_x = 10;
    float highScore_x = 10;
    float highScore_y = 40;
    int font_size = 20;

    float platformSpeed = 0.5;
    float platformwidth = 100;
    float platformheight = 20;
    std::string greenPlatformImage = "green-tile.png";
    std::string bluePlatformImage = "blue-tile.png";
    std::string yellowPlatformImage = "yellow-tile.png";
    std::string redPlatformImage = "red-tile.png";

    float playerAcceleration = 0.5;
    float playerJumpSpeed = 10;
    float playerwidth = 50;
    float playerheight = 50;
    float playerStartX = 100;
    float playerStartY = 100;
    std::string playerImageLeft = "blue-lik-left.png";
    std::string playerImageRight = "blue-lik-right.png";
    std::string playerJumpLeft = "blue-lik-left-odskok.png";
    std::string playerJumpRight = "blue-lik-right-odskok.png";
}
