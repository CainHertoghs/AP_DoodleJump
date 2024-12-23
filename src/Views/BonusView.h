//
// Created by cain on 8/12/24.
//

#ifndef DOODLEJUMP_BONUSVIEW_H
#define DOODLEJUMP_BONUSVIEW_H

/**
 * @file BonusView.h
 * @brief The header file for the BonusView class
 */

#include "../Enums/Enums.h"
#include "EntityView.h"

/**
 * @class BonusView
 * @brief The class that represents the view of the bonus. Inherits from EntityView
 */
class BonusView : public EntityView {
private:
    /**
     * @brief The type of the bonus
     */
  BonusType type;

public:
    /**
     * @brief Update the bonus view
     * @param position The position of the bonus
     */
  void update(std::pair<float, float> position) override;

    /**
     * @brief Constructor for the BonusView
     * @param type The type of the bonus
     */
  explicit BonusView(BonusType type);

    /**
     * @brief Get the type of the bonus
     * @return The type of the bonus
     */
  [[nodiscard]] BonusType getType() const;
};

#endif // DOODLEJUMP_BONUSVIEW_H
