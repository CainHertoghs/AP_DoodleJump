//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_PLATFORMVIEW_H
#define DOODLEJUMP_PLATFORMVIEW_H

#include "../Enums/Enums.h"
#include "EntityView.h"

class PlatformView : public EntityView {
private:
    PlatformType type;

public:
    explicit PlatformView(PlatformType type);

    void update(std::pair<float, float> position) override;

    virtual ~PlatformView() = default;

    [[nodiscard]] PlatformType getType() const;
};

#endif // DOODLEJUMP_PLATFORMVIEW_H
