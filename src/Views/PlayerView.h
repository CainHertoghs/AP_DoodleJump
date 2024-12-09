//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_PLAYERVIEW_H
#define DOODLEJUMP_PLAYERVIEW_H

#include "EntityView.h"

class PlayerView : public EntityView {
private:
    double x;

    double y;
public:
    void update(std::pair<double, double> position) override;

    void print();

    virtual ~PlayerView() = default;

    double getX() const;

    double getY() const;
};


#endif //DOODLEJUMP_PLAYERVIEW_H
