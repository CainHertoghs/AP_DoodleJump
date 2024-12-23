//
// Created by cain on 23/11/24.
//

#ifndef DOODLEJUMP_UTILS_H
#define DOODLEJUMP_UTILS_H

#include <string>

namespace Utils {
    // Window settings
const int windowHeight = 800;
const int windowWidth = 450;
const float score_y = 10;
const float score_x = 10;
const float highScore_x = 10;
const float highScore_y = 40;
const float fps_x = 330;
const float fps_y = 10;
const int fps = 144;

// Bg tile settings
const std::string bgTileImage = "bgTile.png";
const float bgTileHeight = 800;

// Platform settings
const float platformSpeed = 50;
const float platformMoveDistance = windowWidth / 2.0;
const float platformwidth = 50;
const float platformheight = 17;
const float platformStartY = windowHeight - platformheight;
const float platformStartX = windowWidth / 2.0 - platformwidth / 2.0;
const std::string greenPlatformImage = "green-tile.png";
const int minStaticPlatformChance = 10;
const std::string bluePlatformImage = "blue-tile.png";
const int maxHorizontalPlatformChance = 30;
const std::string yellowPlatformImage = "yellow-tile.png";
const int maxVerticalPlatformChance = 30;
const std::string whitePlatformImage = "white-tile.png";
const int maxTemporaryPlatformChance = 30;
const int startPlatformCount = 20;

// Player settings
const float playerAcceleration = 500;
const float playerJumpSpeed = 400;
const float playerHorizontalSpeed = 200;
const float playerWidth = 60;
const float playerHeight = 60;
const float playerStartX = windowWidth / 2.0 - playerWidth / 2.0;
const float playerStartY = 700;
const float playerJumpHeight =
    playerJumpSpeed * playerJumpSpeed / (2 * playerAcceleration) * 0.95;
const std::string playerImageLeft = "blue-lik-left.png";
const std::string playerImageRight = "blue-lik-right.png";
const std::string playerJumpLeft = "blue-lik-left-odskok.png";
const std::string playerJumpRight = "blue-lik-right-odskok.png";

// Bonus settings
const float jetpackTime = 5;
const float jetpackBoost = 1.5;
const float springBoost = 5;
const std::string jetpackImage = "jetpack.png";
const std::string springImage = "spring.png";
const float springWidth = 17;
const float springHeight = 12;
const float jetpackWidth = 26;
const float jetpackHeight = 36;
const int maxBonusChance = 4;

// Score settings
const double staticPlatformScoreChange = 50;
const double horizontalPlatformScoreChange = 100;
const double verticalPlatformScoreChange = 20;
const double jetpackScoreChange = 200;
const double springScoreChange = 100;

} // namespace Utils

#endif // DOODLEJUMP_UTILS_H
