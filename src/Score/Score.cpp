//
// Created by cain on 24/11/24.
//

#include "Score.h"

Score &Score::getInstance() {
    static Score instance;
    return instance;
}

int Score::getScore() const {
    return score;
}

void Score::increaseScore(int amount) {
    score += amount;
    if (score > highScore) {
        highScore = score;
    }
}

void Score::reset() {
    score = 0;
}
