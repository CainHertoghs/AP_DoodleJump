//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_OBSERVER_H
#define DOODLEJUMP_OBSERVER_H

class Observer {
public:
  virtual void update(double scoreChange) = 0;
  virtual ~Observer() = default;
};

#endif // DOODLEJUMP_OBSERVER_H
