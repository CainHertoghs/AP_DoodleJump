//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SUBJECT_H
#define DOODLEJUMP_SUBJECT_H

/**
 * @file Subject.h
 * @brief The header file for the Subject class
 */

#include "../Score/Observer.h"
#include <memory>
#include <vector>

/**
 * @class Subject
 * @brief The class that serves as the subject in the observer pattern.
 */
class Subject {
private:
    /**
     * @brief The list of observers
     */
  std::vector<std::shared_ptr<Observer>> observers;

public:
    /**
     * @brief Attach an observer to the subject
     * @param observer The observer to attach
     */
  void attach(const std::shared_ptr<Observer> &observer);

    /**
     * @brief Detach an observer from the subject
     * @param observer The observer to detach
     */
  void detach(const std::shared_ptr<Observer> &observer);

    /**
     * @brief Notify the observers of a change
     * @param scoreChange The change in score
     */
  void notify(double scoreChange);
};

#endif // DOODLEJUMP_SUBJECT_H
