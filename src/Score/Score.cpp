//
// Created by cain on 24/11/24.
//

#include "Score.h"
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

void Score::setScore(double i) {
  this->score = i;
  if (score > highScore) {
    highScore = score;
  }
}

Score::Score() : score(0), highScore(0) {
  if (std::ifstream file{"../saveFiles/highscore.txt"}) {
    file >> highScore;
  }
}

Score::~Score() {
  std::ofstream file{"../saveFiles/highscore.txt"};
  file.clear();
  if (file.is_open()) {
    file << highScore;
  } else {
    std::cerr << "Could not save high score" << std::endl;
  }
}

void Score::resetHighScore() {
  highScore = 0;

  std::ofstream file{"../saveFiles/highscore.txt"};
  file.clear();
  if (file.is_open()) {
    file << highScore;
  } else {
    std::cerr << "Could not save high score" << std::endl;
  }
}

void Score::update(double scoreChange) { increaseScore(scoreChange); }
