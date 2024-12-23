//
// Created by cain on 14/11/24.
//

#include "Game/Game.h"
#include "Score/Score.h"
#include <iostream>

int main(int argc, char *argv[]) {
  // Run the game
  Game::getInstance().run();

  // Game finished
  return 0;
}

/**
 * @mainpage Doodle Jump Project
 *
 * @section intro_sec Introduction
 *
 * This project is a C++ implementation of the classic game Doodle Jump, developed for the
 * University of Antwerp's advanced programming course.
 */
