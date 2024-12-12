//
// Created by cain on 24/11/24.
//

#include "Subject.h"
#include <algorithm>

void Subject::attach(Observer *observer) { observers.push_back(observer); }

void Subject::detach(Observer *observer) {
  observers.erase(std::remove(observers.begin(), observers.end(), observer),
                  observers.end());
}
