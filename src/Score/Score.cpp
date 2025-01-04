//
// Created by cain on 24/11/24.
//

#include "Score.h"
#include <filesystem>
#include <fstream>
#include <iostream>

double Score::getScore() const { return score; }

void Score::increaseScore(double amount) {
  score += amount;
  if (score > highScore) {
    highScore = score;
  }
}

void Score::reset() { score = 0; }

double Score::getHighScore() const { return highScore; }

Score::Score() : score(0), highScore(0) {}

void Score::resetHighScore() {
  highScore = 0;

  // Write the new high score to the file
  std::ofstream file{"../saveFiles/highscore.txt"};
  file.clear();
  if (file.is_open()) {
    file << highScore;
  } else {
    std::cerr << "Could not save high score" << std::endl;
  }
}

void Score::update(double scoreChange) { increaseScore(scoreChange); }

void Score::loadHighScore() {
  // Check if the file exists
  if (!std::filesystem::exists("../saveFiles/highscore.txt")) {
    return;
  }

  // Load the high score
  if (std::ifstream file{"../saveFiles/highscore.txt"}) {
    file >> highScore;
  } else {
    throw std::runtime_error("Could not load high score");
  }
}

void Score::saveHighScore() {
    // Ensure the saveFiles directory exists
    std::filesystem::path saveDir{"../saveFiles"};
    if (!std::filesystem::exists(saveDir)) {
        std::filesystem::create_directories(saveDir);
    }

    // Write the new high score to the file
    std::ofstream file{"../saveFiles/highscore.txt"};
    if (file.is_open()) {
        file << highScore;
    } else {
        throw std::runtime_error("Could not save high score");
    }
}
