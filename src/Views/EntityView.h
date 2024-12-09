//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_ENTITYVIEW_H
#define DOODLEJUMP_ENTITYVIEW_H

#include "../Score/Observer.h"
#include <chrono>
#include <utility>


class EntityView{
public:
    /**
     * @brief Update the entity view
     * @param Elapsed time since last update
     */
    virtual void update(std::pair<double, double> position) = 0;
    virtual ~EntityView() = default;

};


#endif //DOODLEJUMP_ENTITYVIEW_H
