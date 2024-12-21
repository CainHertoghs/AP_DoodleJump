//
// Created by cain on 24/11/24.
//

#include "Subject.h"
#include <algorithm>

void Subject::attach(const std::shared_ptr<Observer>& observer) { observers.push_back(observer); }

void Subject::detach(const std::shared_ptr<Observer>& observer) {
  observers.erase(std::remove(observers.begin(), observers.end(), observer),
                  observers.end());
}

void Subject::notify(double scoreChange) {
    for (const auto& observer : observers) {
        observer->update(scoreChange);
    }
}
