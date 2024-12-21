//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SUBJECT_H
#define DOODLEJUMP_SUBJECT_H

#include "../Score/Observer.h"
#include <vector>
#include <memory>

class Subject {
private:
  std::vector<std::shared_ptr<Observer>> observers;
public:
  void attach(const std::shared_ptr<Observer>& observer);

  void detach(const std::shared_ptr<Observer>& observer);

    void notify(double scoreChange);
};

#endif // DOODLEJUMP_SUBJECT_H
