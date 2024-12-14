//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_BGTILEVIEW_H
#define DOODLEJUMP_BGTILEVIEW_H

#include "EntityView.h"

class BGTileView : public EntityView {
public:
    void update(std::pair<float, float> position) override;
};

#endif // DOODLEJUMP_BGTILEVIEW_H
