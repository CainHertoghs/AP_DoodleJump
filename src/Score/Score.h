//
// Created by cain on 24/11/24.
//

#ifndef DOODLEJUMP_SCORE_H
#define DOODLEJUMP_SCORE_H

/**
 * @file Score.h
 * @brief Score for the game
 */

#include "Observer.h"

/**
 * @class Score
 * @brief class that serves as score for the game
 */
class Score : public Observer {
private:
  double score;

  double highScore;

public:
  Score();

  ~Score() override;

  /**
   * @brief Get the current score
   * @return The current score
   */
  [[nodiscard]] double getScore() const;

  /**
   * @brief Increase the score by a certain amount
   * @param amount The amount to increase the score by
   */
  void increaseScore(double amount);

  /**
   * @brief Reset the score
   */
  void reset();

  /**
   * @brief Get the high score
   * @return The high score
   */
  [[nodiscard]] double getHighScore() const;

  /**
   * @brief Set the score
   * @param i The score to set
   */
  void setScore(double i);

  /**
   * @brief Reset the high score
   */
  void resetHighScore();

  void update(double scoreChange) override;
};

#endif // DOODLEJUMP_SCORE_H
