//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_BONUSVIEW_H
#define DOODLEJUMP_BONUSVIEW_H

#include "EntityView.h"
#include "../Enums/Enums.h"

class BonusView : public EntityView {
private:
    BonusType type;
public:
  void update(std::pair<float, float> position) override;

    explicit BonusView(BonusType type);

    [[nodiscard]] BonusType getType() const;
};

#endif // DOODLEJUMP_BONUSVIEW_H
