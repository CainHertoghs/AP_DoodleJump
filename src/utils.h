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
const double score_y = 10;
const double score_x = 10;
const double highScore_x = 10;
const double highScore_y = 40;
const double fps_x = 330;
const double fps_y = 10;
const int fps = 144;

// Bg tile settings
const std::string bgTileImage = "bgTile1.png";
const double bgTileHeight = 25;
const double bgTileWidth = 25;

// Platform settings
const double platformSpeed = 50;
const double platformMoveDistance = windowWidth / 2.0;
const double platformWidth = 50;
const double platformHeight = 17;
const double platformStartY = windowHeight - platformHeight;
const double platformStartX = windowWidth / 2.0 - platformWidth / 2.0;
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
const double playerAcceleration = 500;
const double playerJumpSpeed = 400;
const double playerHorizontalSpeed = 200;
const double playerWidth = 60;
const double playerHeight = 60;
const double playerStartX = windowWidth / 2.0 - playerWidth / 2.0;
const double playerStartY = 700;
const double playerJumpHeight =
    playerJumpSpeed * playerJumpSpeed / (2 * playerAcceleration) * 0.95;
const std::string playerImageLeft = "blue-lik-left.png";
const std::string playerImageRight = "blue-lik-right.png";
const std::string playerJumpLeft = "blue-lik-left-odskok.png";
const std::string playerJumpRight = "blue-lik-right-odskok.png";

// Bonus settings
const double jetpackTime = 5;
const double jetpackBoost = 1.5;
const double springBoost = 5;
const std::string jetpackImage = "jetpack.png";
const std::string springImage = "spring.png";
const double springWidth = 17;
const double springHeight = 12;
const double jetpackWidth = 26;
const double jetpackHeight = 36;
const int maxBonusChance = 4;

// Score settings
const double staticPlatformScoreChange = 50;
const double horizontalPlatformScoreChange = 100;
const double verticalPlatformScoreChange = 20;
const double jetpackScoreChange = 200;
const double springScoreChange = 100;

} // namespace Utils

#endif // DOODLEJUMP_UTILS_H
