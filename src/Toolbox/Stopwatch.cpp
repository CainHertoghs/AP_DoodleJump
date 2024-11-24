//
// Created by cain on 24/11/24.
//

#include "Stopwatch.h"

TimePoint Stopwatch::getCurrentTime() {
    return std::chrono::high_resolution_clock::now();
}

Stopwatch::Stopwatch() : start(getCurrentTime()) {}

void Stopwatch::reset() {
    start = getCurrentTime();
}

Stopwatch &Stopwatch::getInstance() {
    static Stopwatch instance;
    return instance;
}
