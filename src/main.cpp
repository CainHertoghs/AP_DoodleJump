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
