//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SUBJECT_H
#define DOODLEJUMP_SUBJECT_H

#include "../Observers/Observer.h"
#include <vector>


class Subject {
private:
    std::vector<Observer*> observers;
public:
    void attach(Observer* observer);

    void detach(Observer* observer);
};


#endif //DOODLEJUMP_SUBJECT_H
