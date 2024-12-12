//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_PLAYERVIEW_H
#define DOODLEJUMP_PLAYERVIEW_H

#include "EntityView.h"

class PlayerView : public EntityView {
public:
    void update(std::pair<float, float> position) override;

    virtual ~PlayerView() = default;
};


#endif //DOODLEJUMP_PLAYERVIEW_H
