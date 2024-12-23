//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_OBSERVER_H
#define DOODLEJUMP_OBSERVER_H

/**
 * @file Observer.h
 * @brief The header file for the Observer class
 */

/**
 * @brief The Observer class is an abstract class that represents an observer in the observer pattern
 */
class Observer {
public:
    /**
     * @brief The update method is called by the subject when the state of the subject changes
     * @param scoreChange The change in score
     */
  virtual void update(double scoreChange) = 0;

    /**
     * @brief The virtual destructor for the Observer class
     */
  virtual ~Observer() = default;
};

#endif // DOODLEJUMP_OBSERVER_H
