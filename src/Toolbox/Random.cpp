//
// Created by cain on 24/11/24.
//

#include "Random.h"

Random &Random::getInstance() {
    static Random instance;
    return instance;
}
